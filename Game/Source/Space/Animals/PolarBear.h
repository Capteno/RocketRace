#pragma once

#include "Space/Animals/Animal.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class PolarBear final : public Animal
	{
	public:
		PolarBear(physx::PxTransform tranform, bool isInBiomeA);
		~PolarBear() = default;
	};
} // namespace RocketRace
