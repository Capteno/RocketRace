#include "stdafx.h"
#include "Space/Animals/Cow.h"

#include "MeshObject/MeshManager.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"
#include "Utils/Random.h"

#include <PxPhysicsAPI.h>


using namespace physx;

namespace RocketRace
{
	namespace
	{
		PxTransform RandomizeRotation(PxTransform t)
		{
			const float randomAngle = Random::Float(0.0f, 2.0f * PxPi);
			const PxQuat randomRotation(randomAngle, t.p.getNormalized());
			t.q = randomRotation * t.q;
			return t;
		}
	}

	Cow::Cow(PxTransform transform, bool isActiveAtStart) :
		Animal(MeshManager::GetInstance().Get("BiomeChaud_Vache.obj", DataPath("Models/BiomeChaud/Animaux/")), RandomizeRotation(transform), PxVec3(2.0f, 2.0f, 2.0f), DENSITY_COW, FORCE_COW, ObjectType::Cow, isActiveAtStart)
	{
	}
} // namespace RocketRace
