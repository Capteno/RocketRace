cbuffer Params
{
	float4x4 matWVP; // la matrice de travail
	float percentage; // le pourcentage de remplissage de la barre
	float3 remplissage; // Ne sert à rien, garanti le multiple de 16
}
struct VSOutput
{
	float4 Pos : SV_Position;
	float2 uv : TEXCOORD0;
};
VSOutput BarVS(float4 Pos : POSITION, float2 uv : TEXCOORD)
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
float4 BarPS(VSOutput vs) : SV_Target
{
	float4 couleurTexture;
	couleurTexture = sourceTexture.Sample(anisotropicWrap, vs.uv);
	if (all(couleurTexture == float4(1, 1, 1, 1)))
	{
		if (vs.uv.x < percentage)
		{
			couleurTexture = float4(0.9, 0.1, 0.1, 1);
		}
		else
		{
			couleurTexture = float4(0.1, 0.85, 1, 1);
		}
	}
	return couleurTexture;        
    
}
technique11 Bar
{
	pass pass0
	{
		SetVertexShader(CompileShader(vs_5_0, BarVS()));
		SetPixelShader(CompileShader(ps_5_0, BarPS()));
		SetGeometryShader(NULL);
	}
}