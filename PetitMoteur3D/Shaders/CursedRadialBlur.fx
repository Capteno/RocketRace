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

SamplerState cmpSampler
{
    Filter = MIN_MAG_MIP_LINEAR;
    AddressU = CLAMP;
    AddressV = CLAMP;
};

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
   
    float2 xy = 2.0 * vs.coordTex.xy - 1.0;
    float r = length(xy);
    float blurLevel = 1.0f;
   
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

    for (int i = 0; i < sampleCount; i++)
    {
        float2 uvOffset = (xy * blurLevel * (r + offsets[i]), xy * blurLevel * (r + offsets[i]));
        float4 col = textureEntree.Sample(SampleState, vs.coordTex + uvOffset);
        col *= weights[i];
        couleurTexture += col;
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