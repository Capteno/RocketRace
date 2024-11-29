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

float2 distort(float2 p, float2 distortion_level)
{
    float theta = atan2(p.y, p.x);
    float r = length(p);
    
    r = pow(r, distortion_level);
    
    p.x = r * cos(theta);
    p.y = r * sin(theta);
    return 0.5 * (p + 1.0);

}


SamplerComparisonState cmpSampler
{
   // sampler state
    Filter = COMPARISON_MIN_MAG_MIP_LINEAR;
    AddressU = MIRROR;
    AddressV = MIRROR;
 
   // sampler comparison state
    ComparisonFunc = LESS_EQUAL;
};

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
   
    float2 xy = 2.0 * vs.coordTex.xy - 1.0;
    float r = length(xy);
    float theta = atan2(xy.y, xy.x);
    //float2 texelSize = float2(1.0f / 1920.0f, 1.0f / 1080.0f);
    //float2 center = { 0.0f, 0.0f };
    float blurLevel = 1.0f;
    

    //float2 positionTexel = (center + xy) * blurLevel;
    
    const int sampleCount = 11;

    float weights[sampleCount];
    weights[0] = 0.0029304029304029304;
    weights[1] = 0.01611721611721612;
    weights[2] = 0.05372405372405373;
    weights[3] = 0.12087912087912088;
    weights[4] = 0.1934065934065934;
    weights[5] = 0.22564102564102564;
    weights[6] = 0.1934065934065934;
    weights[7] = 0.12087912087912088;
    weights[8] = 0.05372405372405373;
    weights[9] = 0.01611721611721612;
    weights[10] = 0.0029304029304029304;

    float offsets[sampleCount];
    
    offsets[0] = -0.05;
    offsets[1] = -0.04;
    offsets[2] = -0.03;
    offsets[3] = -0.02;
    offsets[4] = -0.01;
    offsets[5] = 0.00;
    offsets[6] = 0.01;
    offsets[7] = 0.02;
    offsets[8] = 0.03;
    offsets[9] = 0.04;
    offsets[10] = 0.05;
    

    float4 couleurTexture = { 0,0,0,0};
    if (true) //r>0.1
    {
        for (int i = 0; i < sampleCount; i++)
        {
            float2 uvOffset = offsets[i] * r * blurLevel * float2(cos(theta), sin(theta)); //((offsets[i] * r) * cos(theta), (offsets[i] * r) * sin(theta));
            float4 col = textureEntree.Sample(SampleState, vs.coordTex+uvOffset);
            col *= weights[i];
            couleurTexture += col;
        }
    }
    else
    {
        couleurTexture = textureEntree.Sample(SampleState, vs.coordTex);
        return couleurTexture;
    }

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