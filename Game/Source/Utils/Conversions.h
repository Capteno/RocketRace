#pragma once

#include <PxPhysicsAPI.h>

#include <DirectXMath.h>

namespace RocketRace
{
	// PhysX travaille en repère main droite et le rendu en repère main gauche : on passe de l'un à l'autre
	// en inversant l'axe X. Les calculs restent dans le repère PhysX, on ne convertit qu'au moment de passer au rendu.
	inline DirectX::XMVECTOR ToDirectX(physx::PxVec3 vector) noexcept
	{
		return DirectX::XMVectorSet(-vector.x, vector.y, vector.z, 0.0f);
	}

	inline physx::PxVec3 ToPhysX(DirectX::FXMVECTOR vector) noexcept
	{
		DirectX::XMFLOAT3 v;
		DirectX::XMStoreFloat3(&v, vector);
		return physx::PxVec3(-v.x, v.y, v.z);
	}
} // namespace RocketRace
