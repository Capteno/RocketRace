#pragma once

#include "PhysXObject.h"
#include "../WhenRendSimul.h"

class PhysXStaticObject : public PhysXObject {
protected:
	PxRigidStatic* rigidStatic;

public:
	PhysXStaticObject();
	PhysXStaticObject(const PhysXStaticObject&) = default;
	PhysXStaticObject& operator=(const PhysXStaticObject&) = default;
	PhysXStaticObject(PxRigidStatic* _rigidStatic);
	virtual ~PhysXStaticObject();

	PxRigidStatic* GetRigidStatic() { return rigidStatic; }
	void SetRigidStatic(PxRigidStatic* _rigidStatic) { rigidStatic = _rigidStatic; }
};