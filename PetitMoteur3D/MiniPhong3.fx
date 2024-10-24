cbuffer param
{
    float4x4 viewProj; // la matrice de projection
}

struct VS_Sortie
{
    float3 worldPos : POSITION;
    float4 Pos : SV_Position;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION)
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