cbuffer param
{
    float4x4 matWorldViewProj; // la matrice totale
    float4x4 matWorld; // matrice de transformation dans le monde
    float4x4 viewProj; // la matrice de projection
    float4 vLumiere; // la position de la source d’éclairage (Point)
    float4 vCamera; // la position de la caméra
    float4 vAEcl; // la valeur ambiante de l’éclairage
    float4 vAMat; // la valeur ambiante du matériau
    float4 vDEcl; // la valeur diffuse de l’éclairage
    float4 vDMat; // la valeur diffuse du matériau
}

struct VS_Sortie
{
    float4 Pos : SV_Position;
    float2 coordTex : TEXCOORD3;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.Pos = mul(Pos, matWorldViewProj);
    
    // Coordonnées d’application de texture
    sortie.coordTex = coordTex;

    return sortie;
}

TextureCube textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{

 // Échantillonner la couleur du pixel à partir de la texture
    float4 couleurTexture = textureEntree.Sample(SampleState,
vs.Pos.xyz);

    return couleurTexture;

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