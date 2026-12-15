#pragma once

#include "Space/Animals/Animal.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class Penguin final : public Animal
	{
	public:
		Penguin(physx::PxTransform tranform, bool isActiveAtStart, bool hasHat);
		~Penguin() = default;
	};
} // namespace RocketRace
