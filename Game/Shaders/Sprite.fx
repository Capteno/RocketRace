cbuffer Params
{
	float4x4 matWVP; // la matrice de travail
}
struct VSOutput
{
	float4 Pos : SV_Position;
	float2 uv : TEXCOORD0;
};
VSOutput SpriteVS(float4 Pos : POSITION, float2 uv : TEXCOORD)
{
	VSOutput output = (VSOutput) 0;
	output.Pos = mul(Pos, matWVP);
	//output.Pos.z = output.Pos.w;
// Coordonnées d’application de texture
	output.uv = uv;
	return output;
}
Texture2D sourceTexture; // la texture
SamplerState anisotropicWrap; // l’état de sampling
float4 SpritePS(VSOutput vs) : SV_Target
{
	float4 couleurTexture;
	couleurTexture = sourceTexture.Sample(anisotropicWrap, vs.uv);
	return couleurTexture;
}
technique11 Sprite
{
	pass Sprite
	{
		SetVertexShader(CompileShader(vs_5_0, SpriteVS()));
		SetPixelShader(CompileShader(ps_5_0, SpritePS()));
		SetGeometryShader(NULL);
	}
}