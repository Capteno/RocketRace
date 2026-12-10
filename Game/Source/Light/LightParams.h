#pragma once
#include <DirectXMath.h>

namespace RocketRace
{
	struct LightParams
	{
		DirectX::XMMATRIX matWorldViewProj = DirectX::XMMATRIX();	// les matrices totales des sources d’éclairage
		DirectX::XMVECTOR position = DirectX::XMVECTOR();			// Position de la lumière
		DirectX::XMVECTOR ambient = DirectX::XMVECTOR();			// Composante ambiante
		DirectX::XMVECTOR diffuse = DirectX::XMVECTOR();			// Composante diffuse
		DirectX::XMVECTOR specular = DirectX::XMVECTOR();			// Composante spéculaire
		float isSpot = false;					// Est-ce une lumière spot ?
		float isProj = false;					// Est-ce une lumière projetée ?
		float isReductionAmbient = false;		// Est-ce une réduction de l'ambiante ?
		float maxDistanceAmbient = false;		// Distance maximale pour la réduction de l'ambiante
		//XMFLOAT2 remplissage = XMFLOAT2(66.0f, 66.0f);	// Pour l'alignement
	};
} // namespace RocketRace
