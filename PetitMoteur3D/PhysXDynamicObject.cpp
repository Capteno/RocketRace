#include "stdafx.h"
#include "PhysXDynamicObject.h"
#include "PhysXManager.h"

PhysXDynamicObject::PhysXDynamicObject(PxRigidBody* _rigidDynamic) {
	transform.p = _rigidDynamic->getGlobalPose().p;
	transform.q = _rigidDynamic->getGlobalPose().q;
	rigidDynamic = _rigidDynamic;

	PhysXManager::GetInstance().AddDynamicObject(this);
}
