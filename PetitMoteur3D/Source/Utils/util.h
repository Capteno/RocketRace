#pragma once
#include "PxPhysicsAPI.h"
#include <DirectXMath.h>
#include <filesystem>

#include "Camera/CameraType.h"

using namespace DirectX;
using namespace physx;

// Essayer en envoyant le code d'erreur comme résultat 
// Il ne faut pas oublier de "rattraper" le code... 
template <class Type>
inline void DXEssayer(const Type& Resultat)
{
	if (Resultat != S_OK)
	{
		throw Resultat;
	}
}
// Plus pratique, essayer en envoyant un code spécifique 
// comme résultat 
template <class Type1, class Type2>
inline void DXEssayer(const Type1& Resultat, const Type2& unCode)
{
	if (Resultat != S_OK)
	{
		throw unCode;
	}
}
// Valider un pointeur 
template <class Type>
inline void DXValider(const void* UnPointeur, const Type& unCode)
{
	if (UnPointeur == nullptr)
	{
		throw unCode;
	}
}
// Relâcher un objet COM (un objet DirectX dans notre cas) 
template <class Type>
inline void DXRelacher(Type& UnPointeur) noexcept
{
	if (UnPointeur != nullptr)
	{
		UnPointeur->Release();
		UnPointeur = nullptr;
	}
}


inline void GetFrustumCorners(XMMATRIX matViewProj, XMVECTOR* outCorners) noexcept
{
	// Inverser la matrice de vue-projection
	const XMMATRIX matInv = XMMatrixInverse(nullptr, matViewProj);

	// Définir les coins du frustum dans les coordonnées NDC (espace homogène)
	const XMVECTOR frustumCorners[8] = {
		// Near plane (z = -1) and far plane (z = 1)
		XMVectorSet(-1.0f, -1.0f, 0.0f, 1.0f), // Near bottom-left
		XMVectorSet(1.0f, -1.0f, 0.0f, 1.0f), // Near bottom-right
		XMVectorSet(1.0f,  1.0f, 0.0f, 1.0f), // Near top-right
		XMVectorSet(-1.0f,  1.0f, 0.0f, 1.0f), // Near top-left
		XMVectorSet(-1.0f, -1.0f,  1.0f, 1.0f), // Far bottom-left
		XMVectorSet(1.0f, -1.0f,  1.0f, 1.0f), // Far bottom-right
		XMVectorSet(1.0f,  1.0f,  1.0f, 1.0f), // Far top-right
		XMVectorSet(-1.0f,  1.0f,  1.0f, 1.0f)  // Far top-left
	};

	// Transformer les coins du frustum en coordonnées monde
	for (int i = 0; i < 8; ++i) {
		outCorners[i] = XMVector4Transform(frustumCorners[i], matInv);
		outCorners[i] /= outCorners[i].vector4_f32[3];
	}
}

PxVec3 XMVECTORToPxVec3(XMVECTOR vector);

XMVECTOR PxVec3ToXMVECTOR(PxVec3 vector) noexcept;

PxVec3 PXtoDX(PxVec3 vector);

XMVECTOR PXtoDX(XMVECTOR vector) noexcept;

const std::filesystem::path& DossierExe();