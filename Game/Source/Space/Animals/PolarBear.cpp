#include "stdafx.h"
#include "Space/Animals/PolarBear.h"

#include "MeshObject/MeshManager.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"

#include <PxPhysicsAPI.h>

using namespace physx;

namespace RocketRace
{
	PolarBear::PolarBear(PxTransform transform, bool isActiveAtStart) :
		Animal(MeshManager::GetInstance().Get("BiomeFroid_PolarBear.obj", DataPath("Models/BiomeFroid/Animaux/")), transform, PxVec3(3.5f, 2.0f, 2.0f), DENSITY_POLARBEAR, FORCE_POLARBEAR, ObjectType::PolarBear, isActiveAtStart)
	{
	}
} // namespace RocketRace
