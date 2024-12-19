struct LightParams
{
    float4x4 matWorldViewProj; // les matrices totales des sources d’éclairage
    float4 Position; // Position de la lumière
    float4 Ambient; // Composante ambiante
    float4 Diffuse; // Composante diffuse
    float4 Specular; // Composante spéculaire
    bool isSpot; // Booléen pour la présence d’un spot
    bool isProj; // Booléen pour la présence d’une projection
    bool isReductionAmbient; // Booléen pour la réduction de l’ambiante
    float maxDistanceAmbient; // Distance maximale pour la réduction de l’ambiante
    //float2 remplissage; // Ne sert à rien, garanti le multiple de 16
};

static const int NB_LIGHTS = 9;

static const float3 colorHeadlight = float3(1.0, 0.886850, 0.0); // Jaune
static const float3 colorRearlight = float3(1.0, 0.172802, 0.210455); // Rouge

cbuffer param
{
    float4x4    matWorldViewProj;       // la matrice totale
    float4x4    matWorld;               // matrice de transformation dans le monde
    
    float4      vCamera;                // la position de la caméra
    
    LightParams lights[NB_LIGHTS];      // la position de la source d’éclairage (Point)
    
    float4      vAMat;                  // la valeur ambiante du matériau
    float4      vDMat;                  // la valeur diffuse du matériau
    float4      vSMat;                  // la valeur spéculaire du matériau
    
    float       puissance;              // la puissance de spécularité
    float       bTex;                   // Booléen pour la présence de texture
    float2      remplissage;            // Ne sert à rien, garanti le multiple de 16
}

struct VS_Sortie
{
    float4 Pos : SV_Position;
    float4 PosLight[NB_LIGHTS] : TEXCOORD0;
    float3 Norm : TEXCOORD9;
    float3 vDirLum[NB_LIGHTS] : TEXCOORD10;
    float3 vDirCam : TEXCOORD19;
    float2 coordTex : TEXCOORD20;
    float3 posWorld : TEXCOORD21;
    float3 posLightWorld[NB_LIGHTS] : TEXCOORD22;
};

float LinearizeDepth(float depth, float nearPlane, float farPlane)
{
    return nearPlane * farPlane / (farPlane + depth * (nearPlane - farPlane));
}

SamplerComparisonState cmpSampler
{
   // sampler state
   Filter = COMPARISON_MIN_MAG_MIP_LINEAR;
   AddressU = MIRROR;
   AddressV = MIRROR;
 
   // sampler comparison state
   ComparisonFunc = LESS_EQUAL;
};

float2 texOffset(int u, int v)
{
    return float2(u * 1.0f / 2048, v * 1.0f / 2048);
}

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.Pos = mul(Pos, matWorldViewProj);
    sortie.Norm = mul(float4(Normale, 0.0f), matWorld).xyz;
    
    float3 PosWorld = mul(Pos, matWorld).xyz;
    sortie.vDirCam = vCamera.xyz - PosWorld;
    sortie.coordTex = coordTex;
    
    for (int i = 0; i < NB_LIGHTS; i++)
    {
        sortie.PosLight[i] = mul(Pos, lights[i].matWorldViewProj);
        sortie.vDirLum[i] = lights[i].Position.xyz - PosWorld;
        sortie.posLightWorld[i] = lights[i].Position.xyz;
    }
    sortie.posWorld = PosWorld;

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

Texture2DArray ShadowMaps;

float3 Shadow(float3 N, float3 V, float3 L, float4 vAEcl, float4 vDEcl, float4 vSEcl, int bTex, float3 couleurTexture, float4 PosLight, bool isSpot, bool isProj, bool isReductionAmbient, float distanceFactor, int nSM)
{
    float3 couleurAmbient;
    float3 couleurLight;
    float distanceFactorAmbient = (isReductionAmbient) ? distanceFactor : 1.0;
    
    // Valeur de la composante diffuse
    float3 diff = saturate(dot(N, L));
    
    // R = 2 * (N.L) * N – L
    float3 R = normalize(2 * diff * N - L);
    
    // Calcul de la spécularité
    float3 S = pow(saturate(dot(R, V)), puissance);
    
    if (bTex > 0)
    {
        couleurAmbient = couleurTexture * vAEcl.rgb * distanceFactorAmbient;
        couleurLight = couleurTexture * vDEcl.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
    }
    else
    {
        couleurAmbient = vAEcl.rgb * vAMat.rgb * distanceFactorAmbient;
        couleurLight = vDEcl.rgb * vDMat.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
    }
    
    PosLight.xyz /= PosLight.w;
    
    if ((isSpot || isProj) && (PosLight.x < -1.0f || PosLight.x > 1.0f || PosLight.y < -1.0f || PosLight.y > 1.0f || PosLight.z < 0.0f || PosLight.z > 1.0f)) 
    {
        return couleurAmbient;
    }
    
    if (!isSpot && !isProj && PosLight.z > 1.0f) 
    {
        return 0;
    }
    
    if (!isSpot && !isProj && (PosLight.x < -1.0f || PosLight.x > 1.0f || PosLight.y < -1.0f || PosLight.y > 1.0f /*|| PosLight.z < 0.0f || PosLight.z > 1.0f*/))
    {
        return couleurAmbient + couleurLight;
    }
    
    PosLight.x = PosLight.x * 0.5f + 0.5f;
    PosLight.y = -PosLight.y * 0.5f + 0.5f;
    
    if (ShadowMaps.Sample(SampleState, float3(PosLight.xy, nSM)).r == 1.0f)
    {
        return couleurAmbient;
    }
      
    float orientation = (1.0 - dot(N, L));
    
    if (orientation >= 0.999 && orientation <= 1.001)
    {
        return couleurAmbient;
    }
    
    float bias = max(0.003 * orientation, 0.001);
    PosLight.z -= bias;
    
    float sum = 0;
    
    for (float y = -1.5; y <= 1.5; y += 1.0) {
        for (float x = -1.5; x <= 1.5; x += 1.0) {
            float2 uv = PosLight.xy + texOffset(x, y);
            sum += ShadowMaps.SampleCmpLevelZero(cmpSampler, float3(uv, nSM), PosLight.z);
        }
    }
 
    float shadowFactor = sum / 16.0;

    if (isSpot)
    {
      
        PosLight.x = PosLight.x * 2.0f - 1.0f;
        PosLight.y = -PosLight.y * 2.0f + 1.0f;
        float d = saturate(length(PosLight.xy));
        d = smoothstep(0.0, 1.0, d);
        
        float depth = LinearizeDepth(PosLight.z, 1.0, 200.0);
        float distanceFactor = (200.0 - depth) / (200.0 - 1.0);
        distanceFactor = smoothstep(0.0, 1.0, distanceFactor);
        distanceFactor = distanceFactor * distanceFactor * distanceFactor;
        
        float factor = distanceFactor * (1 - d) * shadowFactor;
        
        return couleurAmbient + couleurLight * factor;
    }
    else
    {
        return couleurAmbient + shadowFactor * couleurLight;
    }
    
}

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{    
    float3 couleurTexture = float3(1.0f, 1.0f, 1.0f);

    if (bTex > 0)
    {
        couleurTexture = textureEntree.Sample(SampleState, vs.coordTex).rgb;
    }

    float3 N = normalize(vs.Norm);
    float3 V = normalize(vs.vDirCam);
    
    float3 couleurFinale = float3(0.0f, 0.0f, 0.0f);
    
    for (int i = 0; i < NB_LIGHTS; i++)
    {
        float distanceFactor = (lights[i].maxDistanceAmbient - length(vs.posLightWorld[i] - vs.posWorld)) / lights[i].maxDistanceAmbient;
        distanceFactor = saturate(distanceFactor);
        distanceFactor = (exp(distanceFactor) - 1.0f) / (exp(1.0f) - 1.0f);
        
        
        couleurFinale += Shadow(N, V, normalize(vs.vDirLum[i]), lights[i].Ambient, lights[i].Diffuse, lights[i].Specular, bTex, couleurTexture, vs.PosLight[i], lights[i].isSpot, lights[i].isProj, lights[i].isReductionAmbient, distanceFactor, i);
    }
    
    bool isHeadlight = abs(vAMat.r - colorHeadlight.r) < 0.01 && abs(vAMat.g - colorHeadlight.g) < 0.01 && abs(vAMat.b - colorHeadlight.b) < 0.01;
    bool isRearlight = abs(vAMat.r - colorRearlight.r) < 0.01 && abs(vAMat.g - colorRearlight.g) < 0.01 && abs(vAMat.b - colorRearlight.b) < 0.01;
    
    if (isHeadlight) 
    {
        return float4(couleurFinale, 1.0);
    }
    else if (isRearlight)
    {
        return float4(couleurFinale, 0.99);
    }
    
    return float4(couleurFinale, 0);
}

technique11 MiniPhong
{
    pass pass0
    {
        SetVertexShader(CompileShader(vs_5_0, MiniPhongVS()));
        SetPixelShader(CompileShader(ps_5_0, MiniPhongPS()));
        SetGeometryShader(NULL);
    }
}