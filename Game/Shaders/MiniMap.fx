cbuffer params
{
	float4x4	matWorldViewProj;	// la matrice totale
	float4		vAMat;				// la valeur ambiante du matériau
	float		bTex;				// Booléen pour la présence de texture
	float3		padding;			// Ne sert à rien, garanti le multiple de 16
}

struct VS_Sortie
{
	float4 Pos      : SV_Position;
	float2 coordTex : TEXCOORD4;
};

VS_Sortie MiniMapVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
	VS_Sortie sortie = (VS_Sortie) 0;
    
	sortie.Pos = mul(Pos, matWorldViewProj);
	sortie.coordTex = coordTex;

	return sortie;
}

Texture2D textureEntree;
SamplerState samplerState;

float4 MiniMapPS(VS_Sortie vs) : SV_Target
{
	if (bTex > 0)
	{
		return textureEntree.Sample(samplerState, vs.coordTex);
	}
	else
	{
		return vAMat;
	}
}

technique11 MiniMap
{
	pass pass0
	{
		SetVertexShader(CompileShader(vs_5_0, MiniMapVS()));
		SetPixelShader(CompileShader(ps_5_0, MiniMapPS()));
		SetGeometryShader(NULL);
	}
}