#pragma once

#include "GameObject/GameObject.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class PolarBear final : public GameObject
	{
	private:
		//bool isGoingToMax = true;

		float posMax = 0.0f;
		float posMin = 0.0f;
		//PxVec3 moveDirection = { 1.0f, 0.0f, 0.0f };	// X pour le moment -> Aléatoire plus tard ?

		//const float vitesse = 0.01f;
		static constexpr float moveDistance = 0.0f;

		bool isHit = false;

	public:
		PolarBear(physx::PxTransform tranform, bool isInBiomeA);
		~PolarBear() = default;

		void SetHit(bool value) noexcept { isHit = value; }

		virtual void Update() override;
	};
} // namespace RocketRace
