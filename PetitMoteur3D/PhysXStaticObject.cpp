#include "stdafx.h"
#include "PhysXStaticObject.h"
#include "PhysXManager.h"

PhysXStaticObject::PhysXStaticObject(PxRigidStatic* _rigidStatic) {
	rigidStatic = _rigidStatic;

	PhysXManager::GetInstance().AddStaticObject(this);
}