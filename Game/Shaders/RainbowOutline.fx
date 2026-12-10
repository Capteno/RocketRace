#include "PostFX.fxh"

static const int BLUR_RADIUS = 20;

cbuffer Params
{
	float4 Color; // Couleur à comparer
}

float ComputeLuminance(float3 color)
{
	const float3 luminanceWeights = float3(0.2126, 0.7152, 0.0722);

	return dot(color, luminanceWeights);
}

Texture2D edgesTexture; // contours nets (passe Combine)

float4 ColorPS(VSOutput vs) : SV_Target
{
	int dimX, dimY;
	sourceTexture.GetDimensions(dimX, dimY);
    
	float lumaM = ComputeLuminance(sourceTexture.Sample(linearClamp, vs.uv).rgb);
	float lumaN = ComputeLuminance(sourceTexture.Sample(linearClamp, vs.uv + float2(0.0, -1.0 / dimY)).rgb);
	float lumaS = ComputeLuminance(sourceTexture.Sample(linearClamp, vs.uv + float2(0.0, 1.0 / dimY)).rgb);
	float lumaW = ComputeLuminance(sourceTexture.Sample(linearClamp, vs.uv + float2(-1.0 / dimX, 0.0)).rgb);
	float lumaE = ComputeLuminance(sourceTexture.Sample(linearClamp, vs.uv + float2(1.0 / dimX, 0.0)).rgb);
    
	float lumaMax = max(lumaM, max(max(lumaN, lumaS), max(lumaW, lumaE)));
	float lumaMin = min(lumaM, min(min(lumaN, lumaS), min(lumaW, lumaE)));
	float contrast = lumaMax - lumaMin;
    
	if (contrast < max(0.0433f, lumaMax * 0.086f))
		return 0;
    
	float4 couleur = sourceTexture.Sample(linearClamp, vs.uv);
    
	return abs(Color - couleur);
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
	for (int i = -BLUR_RADIUS; i <= BLUR_RADIUS; i++)
	{
		float weight = exp(-0.5 * ((float) i / BLUR_RADIUS) * ((float) i / BLUR_RADIUS));
		blurredColor += 4 * sourceTexture.Sample(linearClamp, input.uv + float2(i, 0.0) * texelSize) * weight;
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
	for (int i = -BLUR_RADIUS; i <= BLUR_RADIUS; i++)
	{
		float weight = exp(-0.5 * ((float) i / BLUR_RADIUS) * ((float) i / BLUR_RADIUS));
		blurredColor += sourceTexture.Sample(linearClamp, input.uv + float2(0.0, i) * texelSize) * weight;
		sumWeights += weight;
	}
	return blurredColor / sumWeights;
}

// Étape 4 : halo flou + contours nets. La scène n'est pas réaffichée : contours sur fond noir, voulu.
float4 CombinePS(VSOutput input) : SV_Target
{
	float4 halo = sourceTexture.Sample(linearClamp, input.uv);
	float4 edges = edgesTexture.Sample(linearClamp, input.uv);
	return halo + edges;
}

technique11 RainbowOutline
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