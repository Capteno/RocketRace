#include "PostFX.fxh"

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
	int pixel = 18;
	int2 resolution = int2(1920, 1080);
	float2 tex = vs.coordTex * resolution;
	tex = int2(tex / pixel) * pixel;
	tex = tex / resolution;
    
	return textureEntree.Sample(SampleState, tex);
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