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
    float2 coordTex : TEXCOORD4;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.Pos = mul(Pos, matWorldViewProj);
    
    sortie.coordTex = coordTex;

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
        // Échantillonner la couleur du pixel à partir de la texture
    return textureEntree.Sample(SampleState, vs.coordTex);
        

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