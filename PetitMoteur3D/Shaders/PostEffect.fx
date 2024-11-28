cbuffer param
{
    float2      remplissage;            // Ne sert à rien, garanti le multiple de 16
}

struct VS_Sortie
{
    float4 Pos      : SV_Position;
    float2 coordTex : TEXCOORD4;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    sortie.Pos = Pos;
    sortie.coordTex = coordTex;

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
    float2 xy = 2.0 * vs.coordTex.xy - 1.0;
    float d = length(xy);
    float4 couleurTexture = textureEntree.Sample(SampleState, vs.coordTex);
    
    
    if (d < 0.5)
    {
        // Échantillonner la couleur du pixel à partir de la texture
        return couleurTexture;

    }
    else
    {
        return couleurTexture * float4(1, 0, 1, 1);
    }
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