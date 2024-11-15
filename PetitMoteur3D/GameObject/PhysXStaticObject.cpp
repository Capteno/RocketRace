#include "stdafx.h"
#include "PhysXStaticObject.h"
#include "../PhysXManager.h"

PhysXStaticObject::PhysXStaticObject() {
	rigidStatic = nullptr;
}

PhysXStaticObject::~PhysXStaticObject() {
	if (rigidStatic) {
		rigidStatic->release();
		rigidStatic = nullptr;
	}
}

PhysXStaticObject::PhysXStaticObject(PxRigidStatic* _rigidStatic, SWhenRendSimul::Enum whenRenderSimul) {
	rigidStatic = _rigidStatic;

	if (whenRenderSimul == SWhenRendSimul::eAlwaysRendSimul) {
		PhysXManager::GetInstance().AddStaticAlwaysSimulated(this);
	}
	else if (whenRenderSimul == SWhenRendSimul::eRendSimulBiomeA) {
		PhysXManager::GetInstance().AddStaticCurrentBiome(this);
	}
}