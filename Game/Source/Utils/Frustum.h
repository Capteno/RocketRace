#pragma once

#include "MeshObject/BoundingBox.h"

#include <DirectXMath.h>

#include <array>

namespace RocketRace
{
	// Les 6 plans d'une matrice view×proj (gauche, droite, haut, bas, proche, loin), normales vers l'intérieur
	struct Frustum
	{
		std::array<DirectX::XMFLOAT4, 6> planes{};

		void Extract(DirectX::FXMMATRIX viewProj) noexcept
		{
			DirectX::XMFLOAT4X4 m;
			DirectX::XMStoreFloat4x4(&m, viewProj);
			planes = { {
				{ m._14 + m._11, m._24 + m._21, m._34 + m._31, m._44 + m._41 },
				{ m._14 - m._11, m._24 - m._21, m._34 - m._31, m._44 - m._41 },
				{ m._14 - m._12, m._24 - m._22, m._34 - m._32, m._44 - m._42 },
				{ m._14 + m._12, m._24 + m._22, m._34 + m._32, m._44 + m._42 },
				{ m._13,         m._23,         m._33,         m._43 },			// la 3e colonne est déjà le plan proche
				{ m._14 - m._13, m._24 - m._23, m._34 - m._33, m._44 - m._43 },
			} };
		}

		// Faux seulement si la boîte est entièrement derrière un plan : son sommet le plus avancé y est déjà dehors
		bool Intersects(const BoundingBox& box) const noexcept
		{
			for (const DirectX::XMFLOAT4& p : planes)
			{
				const float x = p.x >= 0 ? box.xMax : box.xMin;
				const float y = p.y >= 0 ? box.yMax : box.yMin;
				const float z = p.z >= 0 ? box.zMax : box.zMin;
				if (p.x * x + p.y * y + p.z * z + p.w < 0)
					return false;
			}
			return true;
		}
	};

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
			outCorners[i] = DirectX::XMVectorDivide(outCorners[i], DirectX::XMVectorSplatW(outCorners[i]));	// division perspective
		}
	}
} // namespace RocketRace
