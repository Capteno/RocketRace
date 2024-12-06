#pragma once
#include <DirectXMath.h>
using namespace DirectX;
struct LightParams
{
	XMMATRIX matWorldViewProj;			// les matrices totales des sources d’éclairage
	XMVECTOR Position;					// Position de la lumière
	XMVECTOR Ambient;					// Composante ambiante
	XMVECTOR Diffuse;					// Composante diffuse
	XMVECTOR Specular;					// Composante spéculaire
};