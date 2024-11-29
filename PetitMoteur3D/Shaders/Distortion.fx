cbuffer param
{
    float2      remplissage;            // Ne sert à rien, garanti le multiple de 16
}

struct VS_Sortie
{
    float4 Pos      : SV_Position;
    float2 coordTex : TEXCOORD4;
};

static const float FLT_MAX = 3.402823e+38;
static const float FLT_MIN = 1.175494e-38;

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    sortie.Pos = Pos;
    sortie.coordTex = coordTex;

    return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState; // l’état de sampling 

float distortion_level = 2.0;

float2 distort(float2 p)
{
    float theta = atan2(p.y, p.x);
    float r = length(p);
    
    r = pow(r, distortion_level);
    
    p.x = r * cos(theta);
    p.y = r * sin(theta);
    return 0.5 * (p + 1.0);

}


float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
    float2 xy = 2.0 * vs.coordTex.xy - 1.0;
    float2 uv;
    float d = length(xy);
    
    
    if (d < 1)
    {
        uv = distort(xy);
    }
    else
    {
        uv = vs.coordTex;
    }
    
    return textureEntree.Sample(SampleState, uv);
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