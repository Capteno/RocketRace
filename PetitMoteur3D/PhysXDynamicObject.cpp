#include "stdafx.h"
#include "PhysXDynamicObject.h"
#include "PhysicsManager.h"

PhysXDynamicObject::PhysXDynamicObject(PxRigidDynamic* _rigidDynamic) {
	transform.p = _rigidDynamic->getGlobalPose().p;
	transform.q = _rigidDynamic->getGlobalPose().q;
	rigidDynamic = _rigidDynamic;

	PhysicsManager::GetInstance().AddDynamicObject(this);
}
