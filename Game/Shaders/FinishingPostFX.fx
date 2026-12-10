#include "PostFX.fxh"

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
	return textureEntree.Sample(SampleState, vs.coordTex);
}

technique11 MiniPhong
{
	pass pass0
	{
		SetVertexShader(CompileShader(vs_5_0, FullscreenVS()));
		SetPixelShader(CompileShader(ps_5_0, MiniPhongPS()));
		SetGeometryShader(NULL);
	}
}