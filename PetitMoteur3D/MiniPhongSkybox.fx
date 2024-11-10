cbuffer param
{
    float4x4 viewProj; // la matrice de projection
}

struct VS_Sortie
{
    float3 worldPos : POSITION;
    float4 PosCamera : SV_Position;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.worldPos = Pos.xyz;
    sortie.PosCamera = mul(float4(Pos.xyz, 0.0f), viewProj);
    if (sortie.PosCamera.w != 0.0f)
        sortie.PosCamera.z = sortie.PosCamera.w;
    else
        sortie.PosCamera.w = sortie.PosCamera.z;
    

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