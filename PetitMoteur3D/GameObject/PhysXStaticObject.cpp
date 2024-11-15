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

PhysXStaticObject::PhysXStaticObject(PxRigidStatic* _rigidStatic, bool isInBiomeA) {
	rigidStatic = _rigidStatic;

	if (isInBiomeA) {
		PhysXManager::GetInstance().AddStaticObject(this);
	}
}