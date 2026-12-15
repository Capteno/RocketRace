#pragma once

#include "Space/Animals/Animal.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class PolarBear final : public Animal
	{
	public:
		PolarBear(physx::PxTransform tranform, bool isActiveAtStart);
		~PolarBear() = default;
	};
} // namespace RocketRace
