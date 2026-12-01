#include "stdafx.h"
#include "GameObject/PhysXDynamicObject.h"
#include "PhysX/PhysXManager.h"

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
