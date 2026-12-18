#include "stdafx.h"
#include "Space/Animals/Cow.h"

#include "Render/MeshManager.h"
#include "Space/PlanetPlacement.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"

#include <PxPhysicsAPI.h>

using namespace physx;

namespace RocketRace
{
	Cow::Cow(PxTransform transform, bool isActiveAtStart) :
		Animal(MeshManager::GetInstance().Get("BiomeChaud_Vache.obj", DataPath("Models/BiomeChaud/Animaux/")), RandomizeRotation(transform), PxVec3(2.0f, 2.0f, 2.0f), DENSITY_COW, FORCE_COW, ObjectType::Cow, isActiveAtStart)
	{
	}
} // namespace RocketRace
