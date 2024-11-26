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
    float4 SunPos : TEXCOORD0;
    float4 MoonPos : TEXCOORD1;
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
    sortie.SunPos = mul(Pos, matSunWorldViewProj);
    sortie.MoonPos = mul(Pos, matMoonWorldViewProj);
    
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

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{    
    float3 couleurAmbient;
    float3 couleurSun;
    float3 couleurMoon;
    
    // Normaliser les paramètres
    float3 N = normalize(vs.Norm);
    float3 L = normalize(vs.vDirLum);
    float3  L2 = normalize(vs.vDirLum2);
    float3 V = normalize(vs.vDirCam);
    
    // Valeur de la composante diffuse
    float3 diff = saturate(dot(N, L));
    float3 diff2 = saturate(dot(N, L2));
    
    // R = 2 * (N.L) * N – L
    float3 R = normalize(2 * diff * N - L);
    float3 R2 = normalize(2 * diff2 * N - L2);
    
    // Calcul de la spécularité
    float3 S = pow(saturate(dot(R, V)), puissance);
    float3 S2 = pow(saturate(dot(R2, V)), puissance);
 
    if (bTex > 0)
    {
        float3 couleurTexture = textureEntree.Sample(SampleState, vs.coordTex).rgb;
    
        couleurAmbient = couleurTexture * (vAEcl.rgb + vAEcl2.rgb) / 2.0f;
        couleurSun = couleurTexture * vDEcl.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
        couleurMoon = couleurTexture * vDEcl2.rgb * diff2 + vSEcl2.rgb * vSMat.rgb * S2;
    }
    else
    {
        couleurAmbient = (vAEcl.rgb + vAEcl2.rgb) / 2.0f * vAMat.rgb;
        couleurSun = vDEcl.rgb * vDMat.rgb * diff + vSEcl.rgb * vSMat.rgb * S;
        couleurMoon = vDEcl2.rgb * vDMat.rgb * diff2 + vSEcl2.rgb * vSMat.rgb * S2;
    }
    
    vs.SunPos.xyz /= vs.SunPos.w;
    vs.MoonPos.xyz /= vs.MoonPos.w;
    
    if ((vs.SunPos.x < -1.0f || vs.SunPos.x > 1.0f || vs.SunPos.y < -1.0f || vs.SunPos.y > 1.0f || vs.SunPos.z < 0.0f || vs.SunPos.z > 1.0f) &&
        (vs.MoonPos.x < -1.0f || vs.MoonPos.x > 1.0f || vs.MoonPos.y < -1.0f || vs.MoonPos.y > 1.0f || vs.MoonPos.z < 0.0f || vs.MoonPos.z > 1.0f)) //Fonctionne car lumière verticale
    {
        return float4(couleurAmbient + couleurSun + couleurMoon, 1.0f);
    }
    
    vs.SunPos.x = vs.SunPos.x * 0.5f + 0.5f;
    vs.SunPos.y = -vs.SunPos.y * 0.5f + 0.5f;
    
    vs.MoonPos.x = vs.MoonPos.x * 0.5f + 0.5f;
    vs.MoonPos.y = -vs.MoonPos.y * 0.5f + 0.5f;
    
    
    float orientation = (1.0 - dot(N, L));
    float bias;
    
    if (orientation >= 0.999 && orientation <= 1.001)
    {
        return float4(couleurAmbient, 1.0f);
    }
    
    bias = max(0.003 * orientation, 0.001);
    vs.SunPos.z -= bias;
    
    float orientation2 = (1.0 - dot(N, L2));
    float bias2;
    
    if (orientation2 >= 0.999 && orientation2 <= 1.001)
    {
        return float4(couleurAmbient, 1.0f);
    }
    
    bias2 = max(0.003 * orientation2, 0.001);
    vs.MoonPos.z -= bias2;
    
    
    //PCF sampling for shadow map
    float sum = 0;
    
    // Perform PCF filtering on a 4x4 texel neighborhood
    for (float y = -1.5; y <= 1.5; y += 1.0)
    {
        for (float x = -1.5; x <= 1.5; x += 1.0)
        {
            sum += ShadowMapSun.SampleCmpLevelZero(cmpSampler, vs.SunPos.xy + texOffset(x, y), vs.SunPos.z);
        }
    }
 
    float shadowFactor = sum / 16.0;

    return float4(couleurAmbient + shadowFactor * (couleurMoon + couleurSun), 1.0f);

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