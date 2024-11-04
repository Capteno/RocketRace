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
    float3 worldPos : POSITION;
    float4 Pos : SV_Position;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.worldPos = Pos.xyz;
    sortie.Pos = mul(float4(Pos.xyz, 0.0f), viewProj);

    return sortie;
}

TextureCube textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
    return textureEntree.Sample(SampleState, 
    vs.worldPos);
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