#include "stdafx.h"
#include "GameObject/PhysXDynamicObject.h"

#include "PhysX/PhysXManager.h"

#include <PxPhysicsAPI.h>

using namespace physx;

namespace RocketRace
{
	PhysXDynamicObject::PhysXDynamicObject() noexcept{ 
		rigidDynamic = nullptr; 
	}

	PhysXDynamicObject::~PhysXDynamicObject() {
		if (rigidDynamic) {
			rigidDynamic = nullptr;
		}
	}

	PhysXDynamicObject::PhysXDynamicObject(PxRigidBody* _rigidDynamic) noexcept {
		rigidDynamic = _rigidDynamic;
	}
} // namespace RocketRace
