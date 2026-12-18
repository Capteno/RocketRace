// Commun à tous les post-effets : triangle plein écran, texture d'entrée et sampler.

struct VSOutput
{
	float4 Pos      : SV_Position;
	float2 uv : TEXCOORD0;
};

// Un seul triangle qui déborde de l'écran, généré sans vertex buffer : côté C++, Draw(3, 0).
// id 0, 1, 2 -> uv (0,0), (2,0), (0,2) -> Pos (-1,1), (3,1), (-1,-3).
VSOutput FullscreenVS(uint id : SV_VertexID)
{
	VSOutput output;
	output.uv = float2((id << 1) & 2, id & 2);
	output.Pos = float4(output.uv * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f), 0.0f, 1.0f);
	return output;
}

Texture2D sourceTexture; // image d'entrée de la passe

SamplerState linearClamp // linéaire en CLAMP : un post-effet ne doit pas lire le bord opposé de l'écran
{
	Filter = MIN_MAG_MIP_LINEAR;
	AddressU = Clamp;
	AddressV = Clamp;
};

// Luminance perçue d'une couleur (coefficients Rec. 709)
float ComputeLuminance(float3 color)
{
	return dot(color, float3(0.2126, 0.7152, 0.0722));
}

// Taille d'un texel de sourceTexture, en uv
float2 SourceTexelSize()
{
	uint width, height;
	sourceTexture.GetDimensions(width, height);
	return 1.0 / float2(width, height);
}

// Flou gaussien 1D de sourceTexture : radius texels de part et d'autre de uv, le long de texelStep (un texel en uv)
float4 GaussianBlur(float2 uv, float2 texelStep, int radius)
{
	float4 blurredColor = 0;
	float sumWeights = 0.0;
	for (int i = -radius; i <= radius; i++)
	{
		const float x = (float) i / radius;
		const float weight = exp(-0.5 * x * x);
		blurredColor += sourceTexture.Sample(linearClamp, uv + i * texelStep) * weight;
		sumWeights += weight;
	}
	return blurredColor / sumWeights;
}
