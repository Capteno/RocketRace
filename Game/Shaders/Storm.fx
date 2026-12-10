SamplerState sampleState
{
	Filter = MIN_MAG_MIP_LINEAR;
	AddressU = Mirror;
	AddressV = Mirror;
};

cbuffer stormParams
{
	float4x4 matWorldViewProj; // la matrice totale
}

struct VS_Sortie
{
	float4 Pos      : SV_Position;
	float2 coordTex : TEXCOORD4;
};

VS_Sortie StormVS(float4 Pos : POSITION, float3 Normale : NORMAL, float2 coordTex : TEXCOORD)
{
	VS_Sortie sortie;
    
	sortie.Pos = mul(Pos, matWorldViewProj);
	sortie.Pos.z = min(sortie.Pos.z, sortie.Pos.w - 0.001f); // Empeche le clipping
    
	sortie.coordTex = coordTex;

	return sortie;
}

Texture2D textureEntree; // la texture

float4 StormPS(VS_Sortie vs) : SV_Target
{
	return textureEntree.Sample(sampleState, vs.coordTex);
}

technique11 Storm
{
	pass pass0
	{
		SetVertexShader(CompileShader(vs_5_0, StormVS()));
		SetPixelShader(CompileShader(ps_5_0, StormPS()));
		SetGeometryShader(NULL);
	}
}