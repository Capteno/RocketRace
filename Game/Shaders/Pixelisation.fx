struct VS_Sortie
{
	float4 Pos      : SV_Position;
	float2 coordTex : TEXCOORD4;
};

VS_Sortie MiniPhongVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
	VS_Sortie sortie = (VS_Sortie) 0;
	sortie.Pos = Pos;
	sortie.coordTex = coordTex;

	return sortie;
}

Texture2D textureEntree; // la texture
SamplerState SampleState // linéaire en CLAMP : un post-effet ne doit pas lire le bord opposé de l'écran
{
	Filter = MIN_MAG_MIP_LINEAR;
	AddressU = Clamp;
	AddressV = Clamp;
};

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
		SetVertexShader(CompileShader(vs_5_0, MiniPhongVS()));
		SetPixelShader(CompileShader(ps_5_0, MiniPhongPS()));
		SetGeometryShader(NULL);
	}
}