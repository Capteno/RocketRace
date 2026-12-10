#include "PostFX.fxh"

float4 FinishingPS(VSOutput vs) : SV_Target
{
	return sourceTexture.Sample(linearClamp, vs.uv);
}

technique11 Finishing
{
	pass Finishing
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, FinishingPS()));
		SetGeometryShader(NULL);
	}
}