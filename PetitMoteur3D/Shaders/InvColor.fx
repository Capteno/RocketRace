struct VS_Sortie
{
    float4 Pos      : SV_Position;
    float2 coordTex : TEXCOORD4;
};

static const int BlurRadius = 20;

SamplerState cmpSampler
{
    Filter = MIN_MAG_MIP_LINEAR;
    AddressU = Mirror;
    AddressV = Mirror;
};

cbuffer param
{
    float4 Color; // Couleur à comparer
}

float ComputeLuminance(float3 color)
{
    const float3 luminanceWeights = float3(0.2126, 0.7152, 0.0722);

    return dot(color, luminanceWeights);
}

VS_Sortie ScreenQuadVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie sortie = (VS_Sortie) 0;
    sortie.Pos = Pos;
    sortie.coordTex = coordTex;

    return sortie;
}

Texture2D textureEntree; // la texture
Texture2D textureEntree2; // la texture

SamplerState SampleState; // l’état de sampling 

float4 ColorPS(VS_Sortie vs) : SV_Target
{
    int dimX, dimY;
    textureEntree.GetDimensions(dimX, dimY);
    
    float lumaM = ComputeLuminance(textureEntree.Sample(cmpSampler, vs.coordTex).rgb);
    float lumaN = ComputeLuminance(textureEntree.Sample(cmpSampler, vs.coordTex + float2(0.0, -1.0 / dimY)).rgb);
    float lumaS = ComputeLuminance(textureEntree.Sample(cmpSampler, vs.coordTex + float2(0.0, 1.0 / dimY)).rgb);
    float lumaW = ComputeLuminance(textureEntree.Sample(cmpSampler, vs.coordTex + float2(-1.0 / dimX, 0.0)).rgb);
    float lumaE = ComputeLuminance(textureEntree.Sample(cmpSampler, vs.coordTex + float2(1.0 / dimX, 0.0)).rgb);
    
    float lumaMax = max(lumaM, max(max(lumaN, lumaS), max(lumaW, lumaE)));
    float lumaMin = min(lumaM, min(min(lumaN, lumaS), min(lumaW, lumaE)));
    float contrast = lumaMax - lumaMin;
    
    if (contrast < max(0.0433f, lumaMax * 0.086f))
        return 0;
    
    float4 couleur = textureEntree.Sample(cmpSampler, vs.coordTex);
    
    return abs(Color - couleur);

}

// Étape 2 : Flou horizontal
float4 BlurHorizontalPS(VS_Sortie input) : SV_Target
{
    int dimX, dimY;
    textureEntree.GetDimensions(dimX, dimY);
    
    float2 texelSize = float2(1.0 / dimX, 0.0);
    float4 blurredColor = float4(0.0, 0.0, 0.0, 0.0);
    float sumWeights = 0.0;

    // Appliquer un flou gaussien horizontal
    for (int i = -BlurRadius; i <= BlurRadius; i++)
    {
        float weight = exp(-0.5 * ((float) i / BlurRadius) * ((float) i / BlurRadius));
        blurredColor += 4 * textureEntree.Sample(cmpSampler, input.coordTex + float2(i, 0.0) * texelSize) * weight;
        sumWeights += weight;
    }
    return blurredColor / sumWeights;
}

// Étape 3 : Flou vertical
float4 BlurVerticalPS(VS_Sortie input) : SV_Target
{
    int dimX, dimY;
    textureEntree.GetDimensions(dimX, dimY);
    
    float2 texelSize = float2(0.0, 1.0 / dimY);
    float4 blurredColor = float4(0.0, 0.0, 0.0, 0.0);
    float sumWeights = 0.0;

    // Appliquer un flou gaussien vertical
    for (int i = -BlurRadius; i <= BlurRadius; i++)
    {
        float weight = exp(-0.5 * ((float) i / BlurRadius) * ((float) i / BlurRadius));
        blurredColor += textureEntree.Sample(cmpSampler, input.coordTex + float2(0.0, i) * texelSize) * weight;
        sumWeights += weight;
    }
    return blurredColor / sumWeights;
}

// Étape 4 : Combinaison avec la scène originale
float4 CombinePS(VS_Sortie input) : SV_Target
{
    float4 original = textureEntree.Sample(cmpSampler, input.coordTex);
    float4 blurred = textureEntree2.Sample(cmpSampler, input.coordTex);
    return original + blurred; // Ajouter le bloom à la scène
}

technique11 ColorEffect
{
    pass Color
    {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, ColorPS()));
    }

    pass BlurHorizontal
    {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, BlurHorizontalPS()));
    }

    pass BlurVertical
    {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, BlurVerticalPS()));
    }

    pass Combine
    {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, CombinePS()));
    }
}