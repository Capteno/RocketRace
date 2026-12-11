#include "stdafx.h"
#include "Space/Animals/Cow.h"

#include "MeshObject/MeshManager.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <cstdlib>

using namespace physx;

namespace RocketRace
{
	namespace
	{
		PxTransform RandomizeRotation(PxTransform t)
		{
			float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * PxPi * 2.0f;
			const PxQuat randomRotation(randomAngle, t.p.getNormalized());
			t.q = randomRotation * t.q;
			return t;
		}
	}

	Cow::Cow(PxTransform transform, bool isInBiomeA) :
		Animal(MeshManager::GetInstance().Get("BiomeChaud_Vache.obj", DataPath("Models/BiomeChaud/Animaux/")), RandomizeRotation(transform), PxVec3(2.0f, 2.0f, 2.0f), DENSITY_COW, FORCE_COW, ObjectType::Cow, isInBiomeA)
	{
	}
} // namespace RocketRace
