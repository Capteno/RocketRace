cbuffer param
{
    float   contrastTreshold;   // Seuil de contraste pour le flou.
    float   relativeThreshold;  // Seuil de contraste relatif pour le flou.
    float   subpixelBlending;   // Facteur de mélange des sous-pixels.
    float   remplissage;        // Ne sert à rien, garanti le multiple de 16
}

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
    
    
    
    float lumaNE = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(1.0 / dimX, -1.0 / dimY)).rgb);
    float lumaNW = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(-1.0 / dimX, -1.0 / dimY)).rgb);
    float lumaSE = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(1.0 / dimX, 1.0 / dimY)).rgb);
    float lumaSW = ComputeLuminance(textureEntree.Sample(SampleState, input.Tex + float2(-1.0 / dimX, 1.0 / dimY)).rgb);
    
    float filter = lumaNE + lumaNW + lumaSE + lumaSW + 2.0 * (lumaN + lumaS + lumaW + lumaE);
    filter /= 12.0;
    filter = abs(filter - lumaM) / contrast;
    filter = saturate(filter);
    
    float blendFactor = smoothstep(0.0, 1.0, filter);
    blendFactor = blendFactor * blendFactor * subpixelBlending;
    
    float horizontal = abs(lumaN + lumaS - 2 * lumaM) + abs(lumaNE + lumaSE - 2 * lumaE) + abs(lumaNW + lumaSW - 2 * lumaW);
    float vertical = abs(lumaW + lumaE - 2 * lumaM) + abs(lumaNE + lumaNW - 2 * lumaN) + abs(lumaSE + lumaSW - 2 * lumaS);
    
    bool isHorizontal = horizontal >= vertical;
    
    float nluma = isHorizontal ? lumaN : lumaW;
    float pluma = isHorizontal ? lumaS : lumaE;
    
    float pixelOffset = isHorizontal ? 1.0 / dimY : 1.0 / dimX;
    
    float ngrad = abs(nluma - lumaM);
    float pgrad = abs(pluma - lumaM);
    
    float oppositeLuma, gradient;
    
    if (pgrad < ngrad)
    {
        pixelOffset = -pixelOffset;
        oppositeLuma = nluma;
        gradient = ngrad;
    }
    else 
    {
        oppositeLuma = pluma;
        gradient = pgrad;
    }
    
    float2 uv = input.Tex;
    
    float2 uvEdge = uv;
    float2 edgeStep;
    
    if (isHorizontal)
    {
        uv.y += pixelOffset * blendFactor;
        uvEdge.x += pixelOffset * 0.5;
        edgeStep = float2(1.0 / dimX, 0.0);
    }
    else
    {
        uv.x += pixelOffset * blendFactor;
        uvEdge.y += pixelOffset * 0.5;
        edgeStep = float2(0.0, 1.0 / dimY);
    }
    
    float edgeLuma = (lumaM + oppositeLuma) * 0.5;
    float gradientThreshold = gradient * 0.5;
    
    float2 puv = uvEdge;
    float pLumaDelta;
    bool pAtEnd = false;
    
    for (int i = 0; i < 2 && !pAtEnd; i++)
    {
        puv += edgeStep;
        float pEdgeLuma = ComputeLuminance(textureEntree.SampleLevel(SampleState, puv, 0).rgb);
        pLumaDelta = pEdgeLuma - edgeLuma;
        pAtEnd = abs(pLumaDelta) >= gradientThreshold;
    }
    return pAtEnd;
    
    
    
    
    
    //return textureEntree.Sample(SampleState, uv);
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
