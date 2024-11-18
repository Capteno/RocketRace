#include "stdafx.h"
#include "PhysXDynamicObject.h"
#include "../PhysXManager.h"

PhysXDynamicObject::PhysXDynamicObject(){ 
	rigidDynamic = nullptr; 
}

PhysXDynamicObject::~PhysXDynamicObject() {
	if (rigidDynamic) {
		rigidDynamic = nullptr;
	}
}

PhysXDynamicObject::PhysXDynamicObject(PxRigidBody* _rigidDynamic, SWhenRendSimul::Enum whenRenderSimul) {
	rigidDynamic = _rigidDynamic;
}
