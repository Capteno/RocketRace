#include "stdafx.h"
#include "PhysXDynamicObject.h"
#include "PhysXManager.h"

PhysXDynamicObject::PhysXDynamicObject(){ 
	rigidDynamic = nullptr; 
}

PhysXDynamicObject::~PhysXDynamicObject() {
	if (rigidDynamic) {
		rigidDynamic->release();
		rigidDynamic = nullptr;
	}
}

PhysXDynamicObject::PhysXDynamicObject(PxRigidBody* _rigidDynamic) {
	rigidDynamic = _rigidDynamic;

	PhysXManager::GetInstance().AddDynamicObject(this);
}
