#pragma once
#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

#include <filesystem>

namespace PM3D
{
	inline void GetFrustumCorners(DirectX::XMMATRIX matViewProj, DirectX::XMVECTOR* outCorners) noexcept
	{
		// Inverser la matrice de vue-projection
		const DirectX::XMMATRIX matInv = DirectX::XMMatrixInverse(nullptr, matViewProj);

		// Définir les coins du frustum dans les coordonnées NDC (espace homogène)
		const DirectX::XMVECTOR frustumCorners[8] = {
			// Near plane (z = -1) and far plane (z = 1)
			DirectX::XMVectorSet(-1.0f, -1.0f, 0.0f, 1.0f), // Near bottom-left
			DirectX::XMVectorSet(1.0f, -1.0f, 0.0f, 1.0f), // Near bottom-right
			DirectX::XMVectorSet(1.0f,  1.0f, 0.0f, 1.0f), // Near top-right
			DirectX::XMVectorSet(-1.0f,  1.0f, 0.0f, 1.0f), // Near top-left
			DirectX::XMVectorSet(-1.0f, -1.0f,  1.0f, 1.0f), // Far bottom-left
			DirectX::XMVectorSet(1.0f, -1.0f,  1.0f, 1.0f), // Far bottom-right
			DirectX::XMVectorSet(1.0f,  1.0f,  1.0f, 1.0f), // Far top-right
			DirectX::XMVectorSet(-1.0f,  1.0f,  1.0f, 1.0f)  // Far top-left
		};

		// Transformer les coins du frustum en coordonnées monde
		for (int i = 0; i < 8; ++i) {
			outCorners[i] = DirectX::XMVector4Transform(frustumCorners[i], matInv);
			outCorners[i] /= outCorners[i].vector4_f32[3];
		}
	}

	physx::PxVec3 XMVECTORToPxVec3(DirectX::XMVECTOR vector);

	DirectX::XMVECTOR PxVec3ToXMVECTOR(physx::PxVec3 vector) noexcept;

	physx::PxVec3 PXtoDX(physx::PxVec3 vector);

	DirectX::XMVECTOR PXtoDX(DirectX::XMVECTOR vector) noexcept;

	const std::filesystem::path& DossierExe();
} // namespace PM3D
