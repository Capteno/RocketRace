static const float3 COLOR_HEADLIGHT = float3(1.0, 1.0, 0.2); // Jaune
static const float3 COLOR_REARLIGHT = float3(1.0, 0.2, 0.2); // Rouge

static const float DIFFUSION = 10.0f; // Coefficient de diffusion pour le bloom.

cbuffer param
{
    float BloomIntensityHL; // Intensité du bloom des headlights
    float BloomIntensityRL; // Intensité du bloom des rearlights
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
    
    bool isHeadlight = color.a == 1.0;
    bool isRearlight = abs(color.a - 0.99) < 0.01;
    
    if (isHeadlight)
    {
        return float4(COLOR_HEADLIGHT * BloomIntensityHL / DIFFUSION, 0.0);
    }
    else if (isRearlight)
    {
        return float4(COLOR_REARLIGHT * BloomIntensityRL / DIFFUSION, 0.0);
    }
    else 
    {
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
        float weight = exp(-0.5 * ((float) i / BlurRadius) * ((float) i / BlurRadius));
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
        float weight = exp(-0.5 * ((float) i / BlurRadius) * ((float) i / BlurRadius));
        blurredColor += DIFFUSION * textureEntree.Sample(SampleState, input.Tex + float2(0.0, i) * texelSize) * weight;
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
