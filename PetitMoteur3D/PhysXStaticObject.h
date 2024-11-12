#pragma once

#include "PhysXObject.h"

class PhysXStaticObject : public PhysXObject {
protected:
	PxRigidStatic* rigidStatic;

public:
	PhysXStaticObject() { rigidStatic = nullptr; }
	PhysXStaticObject(const PhysXStaticObject&) = default;
	PhysXStaticObject& operator=(const PhysXStaticObject&) = default;
	PhysXStaticObject(PxRigidStatic* _rigidStatic);

	PxRigidStatic* GetRigidStatic() { return rigidStatic; }
	void SetRigidStatic(PxRigidStatic* _rigidStatic) { rigidStatic = _rigidStatic; }
};