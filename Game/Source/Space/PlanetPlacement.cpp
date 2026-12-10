#include "stdafx.h"
#include "Space/PlanetPlacement.h"

#include "Utils/Constants.h"

using namespace physx;

namespace RocketRace
{
	PxVec3 SurfaceDirection(PxQuat blenderQuat) noexcept
	{
		const PxQuat q(-blenderQuat.x, -blenderQuat.z, -blenderQuat.y, blenderQuat.w);	// Blender (Z haut) → PhysX (Y haut)
		PxVec3 direction = q.getNormalized().rotate(UP_PHYSX);
		direction.x = -direction.x;
		return direction;
	}

	PxQuat SurfaceRotation(PxVec3 direction) noexcept
	{
		const PxVec3 axis = UP_PHYSX.cross(direction).getNormalized();
		const float angle = PxAcos(UP_PHYSX.dot(direction));
		return PxQuat(angle, axis);
	}

	PxTransform SurfaceTransform(PxQuat blenderQuat, float height) noexcept
	{
		const PxVec3 direction = SurfaceDirection(blenderQuat);
		return PxTransform(direction * (RADIUS_PLANET + height), SurfaceRotation(direction));
	}
} // namespace RocketRace
