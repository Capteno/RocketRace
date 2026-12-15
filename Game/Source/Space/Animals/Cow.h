#pragma once

#include "Space/Animals/Animal.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class Cow final : public Animal
	{
	public:
		Cow(physx::PxTransform tranform, bool isActiveAtStart);
		~Cow() = default;
	};
} // namespace RocketRace
