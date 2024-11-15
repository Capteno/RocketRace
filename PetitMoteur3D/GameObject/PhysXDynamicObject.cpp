#include "stdafx.h"
#include "PhysXDynamicObject.h"
#include "../PhysXManager.h"

PhysXDynamicObject::PhysXDynamicObject(){ 
	rigidDynamic = nullptr; 
}

PhysXDynamicObject::~PhysXDynamicObject() {
	if (rigidDynamic) {
		rigidDynamic->release();
		rigidDynamic = nullptr;
	}
}

PhysXDynamicObject::PhysXDynamicObject(PxRigidBody* _rigidDynamic, bool isInBiomeA) {
	rigidDynamic = _rigidDynamic;
	if (isInBiomeA) {
		PhysXManager::GetInstance().AddDynamicObject(this);
	}
}
