#include "PostFX.fxh"

static const float DISTORTION_LEVEL = 2.0;

// Rayon élevé à la puissance DISTORTION_LEVEL, direction conservée : p * |p|^(N - 1)
float2 distort(float2 p)
{
	return 0.5 * (p * pow(length(p), DISTORTION_LEVEL - 1.0) + 1.0);
}

float4 DistortionPS(VSOutput vs) : SV_Target
{
	float2 xy = 2.0 * vs.uv.xy - 1.0;
	float2 uv;
	float d = length(xy);
    
	if (d < 1)
		uv = distort(xy);
	else
		uv = vs.uv;

	return sourceTexture.Sample(linearClamp, uv);
}

technique11 Distortion
{
	pass Distortion
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, DistortionPS()));
		SetGeometryShader(NULL);
	}
}