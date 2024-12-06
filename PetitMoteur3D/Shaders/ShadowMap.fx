cbuffer param
{
    float4x4 matLightWorldViewProj; // la matrice totale
}

struct VS_Sortie
{
    float4 Pos : SV_Position;
};

VS_Sortie ShadowMapVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    
    sortie.Pos = mul(Pos, matLightWorldViewProj);

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

void ShadowMapPS(VS_Sortie vs)
{    
    //float2 fragPos = vs.Pos.xy;
    

    //float distance = length(fragPos);
    
    //clip(distance - 1); // on clip si la distance est supérieure à 1)

}
technique11 ShadowMap
{
    pass pass0
    {
        SetVertexShader(CompileShader(vs_5_0, ShadowMapVS()));
        SetPixelShader(CompileShader(ps_5_0, ShadowMapPS()));
    }
}