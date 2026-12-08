#pragma once

#include "GameObject/GameObject.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class Penguin final : public GameObject
	{
	private:
		bool isGoingToMax = true;

		float posMax = 0.0f;
		float posMin = 0.0f;
		physx::PxVec3 moveDirection = { 1.0f, 0.0f, 0.0f };	// X pour le moment -> Aléatoire plus tard ?

		static constexpr float speed = 0.01f;
		static constexpr float moveDistance = 0.0f;

		bool isHit = false;

	public:
		Penguin(physx::PxTransform tranform, bool isInBiomeA, bool withHat);
		~Penguin() = default;

		void SetIsHit(bool _bool) noexcept { isHit = _bool; }

		virtual void Update() override;
	};
} // namespace RocketRace
