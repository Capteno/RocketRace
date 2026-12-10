#include "PostFX.fxh"

static const float distortion_level = 2.0;

float2 distort(float2 p)
{
	float theta = atan2(p.y, p.x);
	float r = length(p);
    
	r = pow(r, distortion_level);
    
	p.x = r * cos(theta);
	p.y = r * sin(theta);
    
	return 0.5 * (p + 1.0);
}

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
	float2 xy = 2.0 * vs.coordTex.xy - 1.0;
	float2 uv;
	float d = length(xy);
    
	if (d < 1)
		uv = distort(xy);
	else
		uv = vs.coordTex;

	return textureEntree.Sample(SampleState, uv);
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