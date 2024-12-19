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
	float isSpot = false;				// Est-ce une lumière spot ?
	float isProj = false;				// Est-ce une lumière projetée ?
	float isReductionAmbient = false;	// Est-ce une réduction de l'ambiante ?
	float maxDistanceAmbient;			// Distance maximale pour la réduction de l'ambiante
	//XMFLOAT2 remplissage = XMFLOAT2(66.0f, 66.0f);	// Pour l'alignement
};