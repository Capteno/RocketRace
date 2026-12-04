#pragma once

#include "GameObject/DynamicMeshObject.h"

#include <PxPhysicsAPI.h>

namespace PM3D
{
	class PolarBear : public DynamicMeshObject
	{
	private:
		//bool isGoingToMax = true;

		float posMax = 0.0f;
		float posMin = 0.0f;
		//PxVec3 directionDeplacement = { 1.0f, 0.0f, 0.0f };	// X pour le moment -> Aléatoire plus tard ?

		//const float vitesse = 0.01f;
		static constexpr float distanceDeplacement = 0.0f;

		bool isHit = false;

	public:
		PolarBear() = default;
		PolarBear(physx::PxTransform tranform, bool isInBiomeA);
		~PolarBear() = default;

		void SetIsHit(bool _bool) noexcept { isHit = _bool; }

		virtual void Update() override;
	};
} // namespace PM3D
