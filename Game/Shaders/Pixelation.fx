#include "PostFX.fxh"

static const float PIXEL_SIZE = 18.0; // côté d'un bloc, en pixels d'écran

float4 PixelationPS(VSOutput vs) : SV_Target
{
	float2 resolution;
	sourceTexture.GetDimensions(resolution.x, resolution.y);
	const float2 tex = floor(vs.uv * resolution / PIXEL_SIZE) * PIXEL_SIZE / resolution;

	return sourceTexture.Sample(linearClamp, tex);
}

technique11 Pixelation
{
	pass Pixelation
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, PixelationPS()));
		SetGeometryShader(NULL);
	}
}