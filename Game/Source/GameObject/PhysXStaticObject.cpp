#include "stdafx.h"
#include "GameObject/PhysXStaticObject.h"

#include "PhysX/PhysXManager.h"

#include <PxPhysicsAPI.h>

using namespace physx;

namespace RocketRace
{
	PhysXStaticObject::PhysXStaticObject() noexcept {
		rigidStatic = nullptr;
	}

	PhysXStaticObject::~PhysXStaticObject() {
		if (rigidStatic) {
			rigidStatic->release();
			rigidStatic = nullptr;
		}
	}

	PhysXStaticObject::PhysXStaticObject(PxRigidStatic* _rigidStatic) noexcept {
		rigidStatic = _rigidStatic;
	}
} // namespace RocketRace
