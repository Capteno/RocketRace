cbuffer param
{
    float4x4    matWorldViewProj;       // la matrice totale
    float4x4    matLightWorldViewProj;  // la matrice lumière totale
    float4x4    matWorld;               // matrice de transformation dans le monde
    float4      vLumiere;               // la position de la source d’éclairage (Point)
    float4      vCamera;                // la position de la caméra
    float4      vAEcl;                  // la valeur ambiante de l’éclairage
    float4      vAMat;                  // la valeur ambiante du matériau
    float4      vDEcl;                  // la valeur diffuse de l’éclairage
    float4      vDMat;                  // la valeur diffuse du matériau
    float4      vSEcl;                  // la valeur spéculaire de l’éclairage
    float4      vSMat;                  // la valeur spéculaire du matériau
    float       puissance;              // la puissance de spécularité
    int         bTex;                   // Booléen pour la présence de texture
    float4      remplissage;            // Ne sert à rien, garanti le multiple de 16
}

struct VS_Sortie
{
    float4 Pos      : SV_Position;
    float4 LightPos : TEXCOORD0;
    float3 Norm     : TEXCOORD1;
    float3 vDirLum  : TEXCOORD2;
    float3 vDirCam  : TEXCOORD3;
    float2 coordTex : TEXCOORD4;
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
    sortie.LightPos = mul(Pos, matLightWorldViewProj);
    
    sortie.Norm = mul(float4(Normale, 0.0f), matWorld).xyz;
    
    float3 PosWorld = mul(Pos, matWorld).xyz;
    sortie.vDirLum = vLumiere.xyz - PosWorld;
    sortie.vDirCam = vCamera.xyz - PosWorld;
    
    sortie.coordTex = coordTex;

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

Texture2D ShadowMap;

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{    
    float3 couleurAmbient;
    float3 couleur;
    
    // Normaliser les paramètres
    float3 N = normalize(vs.Norm);
    float3 L = normalize(vs.vDirLum);
    float3 V = normalize(vs.vDirCam);
    
    // Valeur de la composante diffuse
    float3 diff = saturate(dot(N, L));
    
    // R = 2 * (N.L) * N – L
    float3 R = normalize(2 * diff * N - L);
    
    // Calcul de la spécularité
    float3 S = pow(saturate(dot(R, V)), puissance);
    
 
    if (bTex > 0)
    {
        // Échantillonner la couleur du pixel à partir de la texture
        float3 couleurTexture = textureEntree.Sample(SampleState, vs.coordTex).rgb;
    
        // I = A + D * N.L + (R.V)n
        couleurAmbient = couleurTexture * vAEcl.rgb;
        
        // I = A + D * N.L + (R.V)n
        couleur = couleurAmbient + couleurTexture * vDEcl.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
    }
    else
    {
        couleurAmbient = vAEcl.rgb * vAMat.rgb;
        
        couleur = couleurAmbient + vDEcl.rgb * vDMat.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
    }
    
    vs.LightPos.xyz /= vs.LightPos.w;
    
    if (vs.LightPos.x < -1.0f || vs.LightPos.x > 1.0f || vs.LightPos.y < -1.0f || vs.LightPos.y > 1.0f /*|| vs.LightPos.z < 0.0f || vs.LightPos.z > 1.0f*/) //Fonctionne car lumière verticale
    {
        return float4(couleur, 1.0f);
    }
    
    vs.LightPos.x = vs.LightPos.x * 0.5f + 0.5f;
    vs.LightPos.y = -vs.LightPos.y * 0.5f + 0.5f;
    
    
    float orientation = (1.0 - dot(N, L));
    float bias;
    
    if (orientation >= 0.999)
    {
        return float4(couleurAmbient, 1.0f);
    }
    
    bias = max(0.003 * orientation, 0.001);
    vs.LightPos.z -= bias;
    
    //PCF sampling for shadow map
    float sum = 0;
    
    // Perform PCF filtering on a 4x4 texel neighborhood
    for (float y = -1.5; y <= 1.5; y += 1.0)
    {
        for (float x = -1.5; x <= 1.5; x += 1.0)
        {
            sum += ShadowMap.SampleCmpLevelZero(cmpSampler, vs.LightPos.xy + texOffset(x, y), vs.LightPos.z);
        }
    }
 
    float shadowFactor = sum / 16.0;

    return float4(couleurAmbient + shadowFactor * (couleur - couleurAmbient), 1.0f);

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