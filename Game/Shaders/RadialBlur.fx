#include "PostFX.fxh"

cbuffer Params
{
	float   blurLevel;
	float3  padding;
}

float4 RadialBlurPS(VSOutput vs) : SV_Target
{
	static const int SAMPLE_COUNT = 11;

	static const float WEIGHTS[SAMPLE_COUNT] = { // gaussienne normalisée (somme = 1)
		0.0029304029304029304, 0.01611721611721612, 0.05372405372405373, 0.12087912087912088, 0.1934065934065934,
		0.22564102564102564,
		0.1934065934065934, 0.12087912087912088, 0.05372405372405373, 0.01611721611721612, 0.0029304029304029304
	};
	static const float OFFSETS[SAMPLE_COUNT] = { -0.05, -0.04, -0.03, -0.02, -0.01, 0.00, 0.01, 0.02, 0.03, 0.04, 0.05 };

	const float2 direction = blurLevel * (2.0 * vs.uv - 1.0); // du centre vers le pixel
	float4 couleurTexture = 0;
	for (int i = 0; i < SAMPLE_COUNT; i++)
	{
		couleurTexture += WEIGHTS[i] * sourceTexture.Sample(linearClamp, vs.uv + OFFSETS[i] * direction);
	}

	return couleurTexture;
}

technique11 RadialBlur
{
	pass RadialBlur
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, RadialBlurPS()));
		SetGeometryShader(NULL);
	}
}
