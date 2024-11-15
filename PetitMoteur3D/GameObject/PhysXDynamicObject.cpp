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

PhysXDynamicObject::PhysXDynamicObject(PxRigidBody* _rigidDynamic, SWhenRendSimul::Enum whenRenderSimul) {
	rigidDynamic = _rigidDynamic;

	if (whenRenderSimul == SWhenRendSimul::eAlwaysRendSimul) {
		PhysXManager::GetInstance().AddDynamicAlwaysSimulated(this);
	}
	else if (whenRenderSimul == SWhenRendSimul::eRendSimulBiomeA) {
		PhysXManager::GetInstance().AddDynamicCurrentBiome(this);
	}
}
