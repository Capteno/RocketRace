cbuffer Params
{
	float4x4	matWorldViewProj;	// la matrice totale
	float4		vAMat;				// la valeur ambiante du matériau
	float		bTex;				// Booléen pour la présence de texture
	float3		padding;			// Ne sert à rien, garanti le multiple de 16
}

struct VSOutput
{
	float4 Pos      : SV_Position;
	float2 uv : TEXCOORD4;
};

VSOutput MiniMapVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 uv : TEXCOORD)
{
	VSOutput output = (VSOutput) 0;
    
	output.Pos = mul(Pos, matWorldViewProj);
	output.uv = uv;

	return output;
}

Texture2D sourceTexture;
SamplerState anisotropicWrap;

float4 MiniMapPS(VSOutput vs) : SV_Target
{
	if (bTex > 0)
	{
		return sourceTexture.Sample(anisotropicWrap, vs.uv);
	}
	else
	{
		return vAMat;
	}
}

technique11 MiniMap
{
	pass MiniMap
	{
		SetVertexShader(CompileShader(vs_5_0, MiniMapVS()));
		SetPixelShader(CompileShader(ps_5_0, MiniMapPS()));
		SetGeometryShader(NULL);
	}
}