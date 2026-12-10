cbuffer Params
{
	float4x4 viewProj; // la matrice de projection
}

struct VSOutput
{
	float3 worldPos : POSITION;
	float4 PosCamera : SV_Position;
};

VSOutput SkyBoxVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 uv : TEXCOORD)
{
	VSOutput output = (VSOutput) 0;
    
	output.worldPos = Pos.xyz;
	output.PosCamera = mul(float4(Pos.xyz, 0.0f), viewProj);
	if (output.PosCamera.w != 0.0f)
		output.PosCamera.z = output.PosCamera.w;
	else
		output.PosCamera.w = output.PosCamera.z;
    

	return output;
}

TextureCube sourceTexture; // la texture
SamplerState anisotropicWrap; // l’état de sampling 

float4 SkyBoxPS(VSOutput vs) : SV_Target
{
	float3 color = sourceTexture.Sample(anisotropicWrap, vs.worldPos).rgb;
	return float4(color, 0.0f);
}
technique11 SkyBox
{
	pass SkyBox
	{
		SetVertexShader(CompileShader(vs_5_0, SkyBoxVS()));
		SetPixelShader(CompileShader(ps_5_0, SkyBoxPS()));
		SetGeometryShader(NULL);
	}
}