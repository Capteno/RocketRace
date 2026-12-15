#include "stdafx.h"
#include "Space/Animals/Penguin.h"

#include "MeshObject/MeshManager.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"

#include <PxPhysicsAPI.h>

using namespace physx;

namespace RocketRace
{
	Penguin::Penguin(PxTransform transform, bool isActiveAtStart, bool hasHat) :
		Animal(MeshManager::GetInstance().Get(hasHat ? "BiomeFroid_PenguinWithHat.obj" : "BiomeFroid_Penguin.obj", DataPath("Models/BiomeFroid/Animaux/")),
			transform, PxVec3(1.0f, 1.0f, 1.0f), DENSITY_PENGUIN, FORCE_PENGUIN, ObjectType::Penguin, isActiveAtStart)
	{
	}
} // namespace RocketRace
