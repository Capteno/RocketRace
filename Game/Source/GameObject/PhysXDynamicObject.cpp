#include "stdafx.h"
#include "GameObject/PhysXDynamicObject.h"

#include "PhysX/PhysXManager.h"

#include <PxPhysicsAPI.h>

using namespace physx;

namespace RocketRace
{
	PhysXDynamicObject::PhysXDynamicObject(PhysicsBody _physicsBody) noexcept : physicsBody{std::move(_physicsBody)} {}
} // namespace RocketRace
