#include "stdafx.h"
#include "DynamicObject.h"

DynamicObject::DynamicObject() { rigidDynamic = nullptr; }

DynamicObject::DynamicObject(PxRigidDynamic* _rigidDynamic) {

	// Init GameObject
	transform.p = _rigidDynamic->getGlobalPose().p;
	transform.q = _rigidDynamic->getGlobalPose().q;
	rigidDynamic = _rigidDynamic;
}