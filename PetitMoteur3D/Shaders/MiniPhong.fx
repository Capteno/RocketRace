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
    float4 Pos      : SV_Position;
    float3 Norm     : TEXCOORD0;
    float3 vDirLum  : TEXCOORD1;
    float3 vDirLum2 : TEXCOORD2;
    float3 vDirCam  : TEXCOORD3;
    float2 coordTex : TEXCOORD4;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.Pos = mul(Pos, matWorldViewProj);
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

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
    float3 couleur;
    
    // Normaliser les paramètres
    float3 N = normalize(vs.Norm);
    float3 L = normalize(vs.vDirLum);
    float3 L2 = normalize(vs.vDirLum2);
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
        // Échantillonner la couleur du pixel à partir de la texture
        float3 couleurTexture = textureEntree.Sample(SampleState, vs.coordTex).rgb;
        
        // I = A + D * N.L + (R.V)n
        couleur =   couleurTexture * (vAEcl.rgb + vAEcl2.rgb) / 2.0f +
                    couleurTexture * vDEcl.rgb * diff + vSEcl.rgb * vSMat.rgb * S +
                    couleurTexture * vDEcl2.rgb * diff2 + vSEcl2.rgb * vSMat.rgb * S2;
    }
    else
    {
        couleur =   (vAEcl.rgb + vAEcl2.rgb) / 2.0f * vAMat.rgb +
                    vDEcl.rgb * vDMat.rgb * diff + vSEcl.rgb * vSMat.rgb * S +
                    vDEcl2.rgb * vDMat.rgb * diff2 + vSEcl2.rgb * vSMat.rgb * S2;
    }

    return float4(couleur, 1.0f);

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