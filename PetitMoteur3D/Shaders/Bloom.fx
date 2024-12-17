float BloomThreshold = 0.8f; // Seuil de luminosité pour extraire les zones lumineuses.

cbuffer param
{
    float BloomIntensity; // Intensité du bloom.
    int   BlurRadius; // Rayon du flou gaussien.
    float remplissage; // Ne sert à rien, garanti le multiple de 16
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

VS_Sortie ScreenQuadVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
    VS_Sortie output;
    output.Pos = float4(Pos.xyz, 1.0f);
    output.Tex = coordTex;
    return output;
}

// Étape 1 : Extraction des zones lumineuses
float4 ExtractBrightAreasPS(VS_Sortie input) : SV_Target
{
    float4 color = textureEntree.Sample(SampleState, input.Tex);
    //float luminance = dot(color.rgb, float3(0.2126, 0.7152, 0.0722)); // Luminance perceptuelle
    //float luminance = dot(color.rgb, float3(0.4, 0.35294, 0.0)); // Luminance perceptuelle
    //bool isBright = color.rgb == float3(0.4, 0.35294, 0.0);
    //bool isBright = abs(color.r - 0.4) < 0.01 && abs(color.g - 0.35294) < 0.01 && abs(color.b) < 0.01;
    bool isHeadlight = abs(color.a - 1.0) < 0.01;
    if (isHeadlight)
    {
        float lambda = 0.1 * color.r + 0.886850 * color.g + 0.0 * color.b;
        return float4(color.rgb * 1/lambda * BloomIntensity / 10.0, 0.0);
    } else {
        return float4(0.0, 0.0, 0.0, 0.0); // Ignorer les zones sombres
    }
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
        float weight = exp(-0.5 * (i / BlurRadius) * (i / BlurRadius));
        blurredColor += textureEntree.Sample(SampleState, input.Tex + float2(i, 0.0) * texelSize) * weight;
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
        float weight = exp(-0.5 * (i / BlurRadius) * (i / BlurRadius));
        blurredColor += 10*textureEntree.Sample(SampleState, input.Tex + float2(0.0, i) * texelSize) * weight;
        sumWeights += weight;
    }
    return blurredColor / sumWeights;
}

// Étape 4 : Combinaison avec la scène originale
float4 CombinePS(VS_Sortie input) : SV_Target
{
    float4 original = textureEntree.Sample(SampleState, input.Tex);
    float4 blurred = textureEntree2.Sample(SampleState, input.Tex);
    return original + blurred; // Ajouter le bloom à la scène
}

// Techniques
technique11 BloomEffect {
    pass ExtractBrightAreas {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, ExtractBrightAreasPS()));
    }

    pass BlurHorizontal {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, BlurHorizontalPS()));
    }

    pass BlurVertical {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, BlurVerticalPS()));
    }

    pass Combine {
        SetVertexShader(CompileShader(vs_5_0, ScreenQuadVS()));
        SetPixelShader(CompileShader(ps_5_0, CombinePS()));
    }
}
