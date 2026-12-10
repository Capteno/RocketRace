SamplerState linearMirror
{
	Filter = MIN_MAG_MIP_LINEAR;
	AddressU = Mirror;
	AddressV = Mirror;
};

cbuffer Params
{
	float4x4 matWorldViewProj; // la matrice totale
}

struct VSOutput
{
	float4 Pos      : SV_Position;
	float2 uv : TEXCOORD4;
};

VSOutput StormVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 uv : TEXCOORD)
{
	VSOutput output;
    
	output.Pos = mul(Pos, matWorldViewProj);
	output.Pos.z = min(output.Pos.z, output.Pos.w - 0.001f); // Empeche le clipping
    
	output.uv = uv;

	return output;
}

Texture2D sourceTexture; // la texture

float4 StormPS(VSOutput vs) : SV_Target
{
	return sourceTexture.Sample(linearMirror, vs.uv);
}

technique11 Storm
{
	pass Storm
	{
		SetVertexShader(CompileShader(vs_5_0, StormVS()));
		SetPixelShader(CompileShader(ps_5_0, StormPS()));
		SetGeometryShader(NULL);
	}
}