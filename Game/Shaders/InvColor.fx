#include "PostFX.fxh"

static const int BlurRadius = 20;

cbuffer param
{
	float4 Color; // Couleur à comparer
}

float ComputeLuminance(float3 color)
{
	const float3 luminanceWeights = float3(0.2126, 0.7152, 0.0722);

	return dot(color, luminanceWeights);
}

Texture2D textureEntree2; // contours nets (passe Combine)

float4 ColorPS(VS_Sortie vs) : SV_Target
{
	int dimX, dimY;
	textureEntree.GetDimensions(dimX, dimY);
    
	float lumaM = ComputeLuminance(textureEntree.Sample(SampleState, vs.coordTex).rgb);
	float lumaN = ComputeLuminance(textureEntree.Sample(SampleState, vs.coordTex + float2(0.0, -1.0 / dimY)).rgb);
	float lumaS = ComputeLuminance(textureEntree.Sample(SampleState, vs.coordTex + float2(0.0, 1.0 / dimY)).rgb);
	float lumaW = ComputeLuminance(textureEntree.Sample(SampleState, vs.coordTex + float2(-1.0 / dimX, 0.0)).rgb);
	float lumaE = ComputeLuminance(textureEntree.Sample(SampleState, vs.coordTex + float2(1.0 / dimX, 0.0)).rgb);
    
	float lumaMax = max(lumaM, max(max(lumaN, lumaS), max(lumaW, lumaE)));
	float lumaMin = min(lumaM, min(min(lumaN, lumaS), min(lumaW, lumaE)));
	float contrast = lumaMax - lumaMin;
    
	if (contrast < max(0.0433f, lumaMax * 0.086f))
		return 0;
    
	float4 couleur = textureEntree.Sample(SampleState, vs.coordTex);
    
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
		blurredColor += 4 * textureEntree.Sample(SampleState, input.coordTex + float2(i, 0.0) * texelSize) * weight;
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
		blurredColor += textureEntree.Sample(SampleState, input.coordTex + float2(0.0, i) * texelSize) * weight;
		sumWeights += weight;
	}
	return blurredColor / sumWeights;
}

// Étape 4 : halo flou + contours nets. La scène n'est pas réaffichée : contours sur fond noir, voulu.
float4 CombinePS(VS_Sortie input) : SV_Target
{
	float4 halo = textureEntree.Sample(SampleState, input.coordTex);
	float4 edges = textureEntree2.Sample(SampleState, input.coordTex);
	return halo + edges;
}

technique11 ColorEffect
{
	pass Color
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, ColorPS()));
	}

	pass BlurHorizontal
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, BlurHorizontalPS()));
	}

	pass BlurVertical
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, BlurVerticalPS()));
	}

	pass Combine
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, CombinePS()));
	}
}