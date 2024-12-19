cbuffer param
{
    float4x4 matLightWorldViewProj; // la matrice totale
}

struct VS_Sortie
{
    float4 Pos : SV_Position;
};

Texture2D textureEntree : register(t0); // la texture
SamplerState SampleState; // l’état de sampling 

VS_Sortie ShadowMapVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.Pos = mul(Pos, matLightWorldViewProj);

    return sortie;
}

void ShadowMapPS(VS_Sortie vs)
{
}

void ShadowMapSpotPS(VS_Sortie vs)
{
    float2 fragPos = vs.Pos.xy;
    fragPos = fragPos / 2048.0f;
    
    fragPos = fragPos * 2.0f - 1.0f;

    float distance = length(fragPos);
    
    clip(1.0 - distance);
}

void ShadowMapProjPS(VS_Sortie vs)
{
    float2 fragPos = vs.Pos.xy;
    fragPos = fragPos / 2048.0f;
    
    float4 color = textureEntree.Sample(SampleState, fragPos);
    
    bool mask = color.r <= 0.0f;
    if (!mask)
        clip(-1);
}

technique11 ShadowMap
{
    pass pass0
    {
        SetVertexShader(CompileShader(vs_5_0, ShadowMapVS()));
        SetPixelShader(CompileShader(ps_5_0, ShadowMapPS()));
    }
    pass pass1
    {
        SetVertexShader(CompileShader(vs_5_0, ShadowMapVS()));
        SetPixelShader(CompileShader(ps_5_0, ShadowMapSpotPS()));
    }
    pass pass3
    {
        SetVertexShader(CompileShader(vs_5_0, ShadowMapVS()));
        SetPixelShader(CompileShader(ps_5_0, ShadowMapProjPS()));
    }
}