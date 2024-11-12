#include "stdafx.h"
#include "PhysXStaticObject.h"
#include "PhysXManager.h"

PhysXStaticObject::PhysXStaticObject() {
	rigidStatic = nullptr;
}

PhysXStaticObject::~PhysXStaticObject() {
	if (rigidStatic) {
		rigidStatic->release();
		rigidStatic = nullptr;
	}
}

PhysXStaticObject::PhysXStaticObject(PxRigidStatic* _rigidStatic) {
	rigidStatic = _rigidStatic;

	PhysXManager::GetInstance().AddStaticObject(this);
}