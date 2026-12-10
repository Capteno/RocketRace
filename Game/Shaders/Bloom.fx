#include "PostFX.fxh"

static const float3 HEADLIGHT_GLOW = float3(1.0, 1.0, 0.2); // couleur du halo des phares (jaune)
static const float3 REARLIGHT_GLOW = float3(1.0, 0.2, 0.2); // couleur du halo des feux arrière (rouge)

static const float DIFFUSION = 10.0f; // Coefficient de diffusion pour le bloom.

cbuffer Params
{
	float BloomIntensityHL; // Intensité du bloom des headlights
	float BloomIntensityRL; // Intensité du bloom des rearlights
	int   BlurRadius; // Rayon du flou gaussien.
	float padding; // Ne sert à rien, garanti le multiple de 16
}

Texture2D bloomTexture; // Texture du bloom flouté (passe Combine).

// Étape 1 : Extraction des zones lumineuses
float4 ExtractBrightAreasPS(VSOutput input) : SV_Target
{
	float4 color = sourceTexture.Sample(linearClamp, input.uv);
    
	bool isHeadlight = color.a == 1.0;
	bool isRearlight = abs(color.a - 0.99) < 0.01;
    
	if (isHeadlight)
	{
		return float4(HEADLIGHT_GLOW * BloomIntensityHL / DIFFUSION, 0.0);
	}
	else if (isRearlight)
	{
		return float4(REARLIGHT_GLOW * BloomIntensityRL / DIFFUSION, 0.0);
	}
	else 
	{
		return float4(0.0, 0.0, 0.0, 0.0); // Ignorer les zones sombres
	}
}

// Étape 2 : Flou horizontal
float4 BlurHorizontalPS(VSOutput input) : SV_Target
{
	int dimX, dimY;
	sourceTexture.GetDimensions(dimX, dimY);
    
	float2 texelSize = float2(1.0 / dimX, 0.0);
	float4 blurredColor = float4(0.0, 0.0, 0.0, 0.0);
	float sumWeights = 0.0;

	// Appliquer un flou gaussien horizontal
	for (int i = -BlurRadius; i <= BlurRadius; i++)
	{
		float weight = exp(-0.5 * ((float) i / BlurRadius) * ((float) i / BlurRadius));
		blurredColor += sourceTexture.Sample(linearClamp, input.uv + float2(i, 0.0) * texelSize) * weight;
		sumWeights += weight;
	}
	return blurredColor / sumWeights;
}

// Étape 3 : Flou vertical
float4 BlurVerticalPS(VSOutput input) : SV_Target
{
	int dimX, dimY;
	sourceTexture.GetDimensions(dimX, dimY);
    
	float2 texelSize = float2(0.0, 1.0 / dimY);
	float4 blurredColor = float4(0.0, 0.0, 0.0, 0.0);
	float sumWeights = 0.0;

	// Appliquer un flou gaussien vertical
	for (int i = -BlurRadius; i <= BlurRadius; i++)
	{
		float weight = exp(-0.5 * ((float) i / BlurRadius) * ((float) i / BlurRadius));
		blurredColor += DIFFUSION * sourceTexture.Sample(linearClamp, input.uv + float2(0.0, i) * texelSize) * weight;
		sumWeights += weight;
	}
	return blurredColor / sumWeights;
}

// Étape 4 : Combinaison avec la scène originale
float4 CombinePS(VSOutput input) : SV_Target
{
	float4 original = sourceTexture.Sample(linearClamp, input.uv);
	float4 blurred = bloomTexture.Sample(linearClamp, input.uv);
	return original + blurred; // Ajouter le bloom à la scène
}

// Techniques
technique11 Bloom {
	pass ExtractBrightAreas {
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, ExtractBrightAreasPS()));
	}

	pass BlurHorizontal {
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, BlurHorizontalPS()));
	}

	pass BlurVertical {
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, BlurVerticalPS()));
	}

	pass Combine {
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, CombinePS()));
	}
}
