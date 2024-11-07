#include "stdafx.h"
#include "PhysXStaticObject.h"

PhysXStaticObject::PhysXStaticObject(PxRigidStatic* _rigidStatic) {
	transform.p = _rigidStatic->getGlobalPose().p;
	transform.q = _rigidStatic->getGlobalPose().q;
	rigidStatic = _rigidStatic;

	//PhysicsManager::AddStaticObject(this);
}