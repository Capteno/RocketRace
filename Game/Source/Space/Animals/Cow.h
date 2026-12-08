#pragma once

#include "GameObject/GameObject.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class Cow final : public GameObject
	{
	private:
		bool isGoingToMax = true;

		float posMax = 0.0f;
		float posMin = 0.0f;
		physx::PxVec3 moveDirection = { 1.0f, 0.0f, 0.0f };	// X pour le moment -> Aléatoire plus tard ?

		static constexpr float speed = 0.01f;
		static constexpr float moveDistance	= 5.0f;

		bool isHit = false;

	public:
		Cow(physx::PxTransform tranform, bool isInBiomeA);
		~Cow() = default;

		void SetIsHit(bool _bool) noexcept { isHit = _bool; }

		virtual void Update() override;
	};
} // namespace RocketRace
