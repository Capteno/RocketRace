#pragma once

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	// Direction centre → objet à partir d'un quaternion exporté de Blender (les repères diffèrent)
	physx::PxVec3 SurfaceDirection(physx::PxQuat blenderQuat) noexcept;

	// Rotation qui amène UP_PHYSX sur direction : l'objet tient debout sur la planète
	physx::PxQuat SurfaceRotation(physx::PxVec3 direction) noexcept;

	// Objet posé à RADIUS_PLANET + height du centre, dans la direction donnée par Blender
	physx::PxTransform SurfaceTransform(physx::PxQuat blenderQuat, float height) noexcept;

	// Même transform, tourné d'un angle aléatoire autour de la normale à la planète : varie l'aspect des objets posés
	physx::PxTransform RandomizeRotation(physx::PxTransform transform);
} // namespace RocketRace
