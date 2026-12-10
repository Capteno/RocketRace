// Commun à tous les post-effets : triangle plein écran, texture d'entrée et sampler.

struct VS_Sortie
{
	float4 Pos      : SV_Position;
	float2 coordTex : TEXCOORD0;
};

// Un seul triangle qui déborde de l'écran, généré sans vertex buffer : côté C++, Draw(3, 0).
// id 0, 1, 2 -> coordTex (0,0), (2,0), (0,2) -> Pos (-1,1), (3,1), (-1,-3).
VS_Sortie FullscreenVS(uint id : SV_VertexID)
{
	VS_Sortie sortie;
	sortie.coordTex = float2((id << 1) & 2, id & 2);
	sortie.Pos = float4(sortie.coordTex * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f), 0.0f, 1.0f);
	return sortie;
}

Texture2D textureEntree; // image d'entrée de la passe

SamplerState SampleState // linéaire en CLAMP : un post-effet ne doit pas lire le bord opposé de l'écran
{
	Filter = MIN_MAG_MIP_LINEAR;
	AddressU = Clamp;
	AddressV = Clamp;
};
