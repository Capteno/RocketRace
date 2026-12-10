#include "PostFX.fxh"

float4 PixelationPS(VSOutput vs) : SV_Target
{
	int pixel = 18;
	int2 resolution = int2(1920, 1080);
	float2 tex = vs.uv * resolution;
	tex = int2(tex / pixel) * pixel;
	tex = tex / resolution;
    
	return sourceTexture.Sample(linearClamp, tex);
}

technique11 Pixelation
{
	pass pass0
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, PixelationPS()));
		SetGeometryShader(NULL);
	}
}