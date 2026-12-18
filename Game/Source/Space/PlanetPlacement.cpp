#include "stdafx.h"
#include "Space/PlanetPlacement.h"

#include "Utils/Constants.h"
#include "Utils/Random.h"

using namespace physx;

namespace RocketRace
{
	PxVec3 SurfaceDirection(PxQuat blenderQuat) noexcept
	{
		// Axe Z (haut) de l'objet dans Blender, converti en axes PhysX : x → -x, y ↔ z
		const PxVec3 blenderUp = blenderQuat.getNormalized().getBasisVector2();
		return PxVec3(-blenderUp.x, blenderUp.z, blenderUp.y);
	}

	PxQuat SurfaceRotation(PxVec3 direction) noexcept
	{
		return PxShortestRotation(UP_PHYSX, direction);
	}

	PxTransform SurfaceTransform(PxQuat blenderQuat, float height) noexcept
	{
		const PxVec3 direction = SurfaceDirection(blenderQuat);
		return PxTransform(direction * (RADIUS_PLANET + height), SurfaceRotation(direction));
	}

	PxTransform RandomizeRotation(PxTransform transform)
	{
		const float randomAngle = Random::Float(0.0f, 2.0f * PxPi);
		transform.q = PxQuat(randomAngle, transform.p.getNormalized()) * transform.q;
		return transform;
	}
} // namespace RocketRace
