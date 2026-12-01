#pragma once
#include <DirectXMath.h>
using namespace DirectX;
struct LightParams
{
	XMMATRIX matWorldViewProj = XMMATRIX();	// les matrices totales des sources d’éclairage
	XMVECTOR Position = XMVECTOR();			// Position de la lumière
	XMVECTOR Ambient = XMVECTOR();			// Composante ambiante
	XMVECTOR Diffuse = XMVECTOR();			// Composante diffuse
	XMVECTOR Specular = XMVECTOR();			// Composante spéculaire
	float isSpot = false;					// Est-ce une lumière spot ?
	float isProj = false;					// Est-ce une lumière projetée ?
	float isReductionAmbient = false;		// Est-ce une réduction de l'ambiante ?
	float maxDistanceAmbient = false;		// Distance maximale pour la réduction de l'ambiante
	//XMFLOAT2 remplissage = XMFLOAT2(66.0f, 66.0f);	// Pour l'alignement
};