// Trims the algorithm from processing darks.
//   0.0833 - upper limit (default, the start of visible unfiltered edges)
//   0.0625 - high quality (faster)
//   0.0312 - visible limit (slower)
float contrastTreshold = 0.0833f; // Seuil de contraste pour le flou.


// The minimum amount of local contrast required to apply algorithm.
//   0.333 - too little (faster)
//   0.250 - low quality
//   0.166 - default
//   0.125 - high quality 
//   0.063 - overkill (slower)
float relativeThreshold = 0.166f; // Seuil de contraste relatif pour le flou.


// Textures et samplers
Texture2D textureEntree : register(t0); // Texture contenant la scène initiale.
Texture2D textureEntree2 : register(t1); // Texture contenant la scène initiale.
SamplerState SampleState : register(s0); // Sampler pour les textures.

struct VS_Sortie
{
    float4 Pos : SV_Position;
    float2 Tex : TEXCOORD0;
};

float ComputeLuminance(float3 color)
{
    const float3 luminanceWeights = float3(0.2126, 0.7152, 0.0722);

    return dot(color, luminanceWeights);
}

VS_Sortie ScreenQuadVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie output;
    output.Pos = float4(Pos.xyz, 1.0f);
    output.Tex = coordTex;
    return output;
}

// Étape 1 : Extraction des zones lumineuses
float4 LumaPS(VS_Sortie input) : SV_Target
{
    return textureEntree.Sample(SampleState, input.Tex);
}

// Étape 2 : Flou
float4 BlurPS(VS_Sortie input) : SV_Target
{
    int dimX, dimY;
    textureEntree.GetDimensions(dimX, dimY);
    
    float lumaM = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex).rgb);
    float lumaN = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(0.0, -1.0 / dimY)).rgb);
    float lumaS = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(0.0, 1.0 / dimY)).rgb);
    float lumaW = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(-1.0 / dimX, 0.0)).rgb);
    float lumaE = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(1.0 / dimX, 0.0)).rgb);
    
    float lumaMax = max(lumaM, max(max(lumaN, lumaS), max(lumaW, lumaE)));
    float lumaMin = min(lumaM, min(min(lumaN, lumaS), min(lumaW, lumaE)));
    float contrast = lumaMax - lumaMin;
    
    if (contrast < max(contrastTreshold, lumaMax * relativeThreshold))
        return textureEntree.Sample(SampleState, input.Tex);
    
    float lumaNE = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(1.0 / dimX, -1.0 / dimY)).rgb);
    float lumaNW = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(-1.0 / dimX, -1.0 / dimY)).rgb);
    float lumaSE = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(1.0 / dimX, 1.0 / dimY)).rgb);
    float lumaSW = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(-1.0 / dimX, 1.0 / dimY)).rgb);
    
    float filter = lumaNE + lumaNW + lumaSE + lumaSW + 2.0 * (lumaN + lumaS + lumaW + lumaE);
    filter /= 12.0;
    filter = abs(filter - lumaM) / contrast;
    filter = saturate(filter);
    
    float blendFactor = smoothstep(0.0, 1.0, filter);
    blendFactor = blendFactor * blendFactor;
    
    float horizontal = abs(lumaN + lumaS - 2 * lumaM) + abs(lumaNE + lumaSE - 2 * lumaE) + abs(lumaNW + lumaSW - 2 * lumaW);
    float vertical = abs(lumaW + lumaE - 2 * lumaM) + abs(lumaNE + lumaNW - 2 * lumaN) + abs(lumaSE + lumaSW - 2 * lumaS);
    
    bool isHorizontal = horizontal >= vertical;
    
    float nluma = isHorizontal ? lumaN : lumaW;
    float pluma = isHorizontal ? lumaS : lumaE;
    
    float pixelOffset = isHorizontal ? 1.0 / dimY : 1.0 / dimX;
    
    float ngrad = abs(nluma - lumaM);
    float pgrad = abs(pluma - lumaM);
    
    if (pgrad < ngrad)
    {
        pixelOffset = -pixelOffset;
    }
    
    float2 uv = input.Tex;
    
    if (isHorizontal)
    {
        uv.y += pixelOffset * blendFactor;
    }
    else
    {
        uv.x += pixelOffset * blendFactor;
    }
    
    return textureEntree.Sample(SampleState, uv);
}

// Techniques
technique11 FXAAEffect {
    pass Luma {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, LumaPS()));
    }

    pass Blur {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, BlurPS()));
    }
}
