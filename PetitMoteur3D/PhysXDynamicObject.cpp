#include "stdafx.h"
#include "PhysXDynamicObject.h"
#include "PhysXManager.h"

PhysXDynamicObject::PhysXDynamicObject(PxRigidBody* _rigidDynamic) {
	rigidDynamic = _rigidDynamic;

	PhysXManager::GetInstance().AddDynamicObject(this);
}
