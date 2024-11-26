cbuffer param
{
    float4x4    matWorldViewProj;       // la matrice totale
    float4x4    matSunWorldViewProj;    // la matrice totale
    float4x4    matMoonWorldViewProj;   // la matrice totale
    float4x4    matWorld;               // matrice de transformation dans le monde
    
    float4      vCamera;                // la position de la caméra
    
    float4      vLumiere;               // la position de la source d’éclairage (Point)
    float4      vAEcl;                  // la valeur ambiante de l’éclairage
    float4      vDEcl;                  // la valeur diffuse de l’éclairage
    float4      vSEcl;                  // la valeur spéculaire de l’éclairage
    
    float4      vLumiere2;              // la position de la source d’éclairage (Point)
    float4      vAEcl2;                 // la valeur ambiante de l’éclairage
    float4      vDEcl2;                 // la valeur diffuse de l’éclairage
    float4      vSEcl2;                 // la valeur spéculaire de l’éclairage
    
    float4      vAMat;                  // la valeur ambiante du matériau
    float4      vDMat;                  // la valeur diffuse du matériau
    float4      vSMat;                  // la valeur spéculaire du matériau
    
    float       puissance;              // la puissance de spécularité
    int         bTex;                   // Booléen pour la présence de texture
    float4      remplissage;            // Ne sert à rien, garanti le multiple de 16
}

struct VS_Sortie
{
    float4 Pos : SV_Position;
    float4 PosSun : TEXCOORD0;
    float4 PosMoon : TEXCOORD1;
    float3 Norm : TEXCOORD2;
    float3 vDirLum : TEXCOORD3;
    float3 vDirLum2 : TEXCOORD4;
    float3 vDirCam : TEXCOORD5;
    float2 coordTex : TEXCOORD6;
};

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
    sortie.PosSun = mul(Pos, matSunWorldViewProj);
    sortie.PosMoon = mul(Pos, matMoonWorldViewProj);
    
    sortie.Norm = mul(float4(Normale, 0.0f), matWorld).xyz;
    
    float3 PosWorld = mul(Pos, matWorld).xyz;
    sortie.vDirLum = vLumiere.xyz - PosWorld;
    sortie.vDirLum2 = vLumiere2.xyz - PosWorld;
    sortie.vDirCam = vCamera.xyz - PosWorld;
    
    sortie.coordTex = coordTex;

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

Texture2D ShadowMapSun;
Texture2D ShadowMapMoon;

float3 Shadow(float3 N, float3 V, float3 L, float4 vAEcl, float4 vDEcl, float4 vSEcl, int bTex, float3 couleurTexture, float4 PosLight, Texture2D ShadowMap)
{
    float3 couleurAmbient;
    float3 couleurLight;
    
    // Valeur de la composante diffuse
    float3 diff = saturate(dot(N, L));
    
    // R = 2 * (N.L) * N – L
    float3 R = normalize(2 * diff * N - L);
    
    // Calcul de la spécularité
    float3 S = pow(saturate(dot(R, V)), puissance);
    
    if (bTex > 0)
    {
        couleurAmbient = couleurTexture * (vAEcl.rgb + vAEcl2.rgb) / 2.0f;
        couleurLight = couleurTexture * vDEcl.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
    }
    else
    {
        couleurAmbient = (vAEcl.rgb + vAEcl2.rgb) / 2.0f * vAMat.rgb;
        couleurLight = vDEcl.rgb * vDMat.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
    }
    
    PosLight.xyz /= PosLight.w;
    
    if ((PosLight.x < -1.0f || PosLight.x > 1.0f || PosLight.y < -1.0f || PosLight.y > 1.0f /*|| PosLight.z < 0.0f || PosLight.z > 1.0f*/)) //Fonctionne car lumière verticale
    {
        return couleurAmbient + couleurLight;
    }
    
    PosLight.x = PosLight.x * 0.5f + 0.5f;
    PosLight.y = -PosLight.y * 0.5f + 0.5f;
      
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
            sum += ShadowMap.SampleCmpLevelZero(cmpSampler, PosLight.xy + texOffset(x, y), PosLight.z);
        }
    }
 
    float shadowFactor = sum / 16.0;

    return couleurAmbient + shadowFactor * couleurLight;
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
    
    couleurFinale += Shadow(N, V, normalize(vs.vDirLum), vAEcl, vDEcl, vSEcl, bTex, couleurTexture, vs.PosSun, ShadowMapSun);
    couleurFinale += Shadow(N, V, normalize(vs.vDirLum2), vAEcl2, vDEcl2, vSEcl2, bTex, couleurTexture, vs.PosMoon, ShadowMapMoon);
    
    return float4(couleurFinale, 1.0f);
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