struct VS_Sortie
{
	float4 Pos : SV_Position;
	float2 coordTex : TEXCOORD4;
};

cbuffer param
{
	float   blurLevel;
	float3  remplissage;
}

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
	VS_Sortie sortie = (VS_Sortie) 0;
	sortie.Pos = Pos;
	sortie.coordTex = coordTex;

	return sortie;
}

Texture2D textureEntree; // la texture

SamplerState cmpSampler
{
	Filter = MIN_MAG_MIP_LINEAR;
	AddressU = Clamp;
	AddressV = Clamp;
};

float4 MiniPhongPS(VS_Sortie vs) : SV_Target
{
	const int sampleCount = 11;

	static const float weights[sampleCount] = { // gaussienne normalisée (somme = 1)
		0.0029304029304029304, 0.01611721611721612, 0.05372405372405373, 0.12087912087912088, 0.1934065934065934,
		0.22564102564102564,
		0.1934065934065934, 0.12087912087912088, 0.05372405372405373, 0.01611721611721612, 0.0029304029304029304
	};
	static const float offsets[sampleCount] = { -0.05, -0.04, -0.03, -0.02, -0.01, 0.00, 0.01, 0.02, 0.03, 0.04, 0.05 };

	const float2 direction = blurLevel * (2.0 * vs.coordTex - 1.0); // du centre vers le pixel
	float4 couleurTexture = 0;
	for (int i = 0; i < sampleCount; i++)
	{
		couleurTexture += weights[i] * textureEntree.Sample(cmpSampler, vs.coordTex + offsets[i] * direction);
	}

	return couleurTexture;
}

technique11 RadialBlur
{
	pass RadialBlur
	{
		SetVertexShader(CompileShader(vs_5_0, MiniPhongVS()));
		SetPixelShader(CompileShader(ps_5_0, MiniPhongPS()));
		SetGeometryShader(NULL);
	}
}
