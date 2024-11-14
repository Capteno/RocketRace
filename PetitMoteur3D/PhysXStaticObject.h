#pragma once

#include "PhysXObject.h"

class PhysXStaticObject : public PhysXObject {
protected:
	PxRigidStatic* rigidStatic;

public:
	PhysXStaticObject();
	PhysXStaticObject(const PhysXStaticObject&) = default;
	PhysXStaticObject& operator=(const PhysXStaticObject&) = default;
	PhysXStaticObject(PxRigidStatic* _rigidStatic, bool isInBiomeA);
	virtual ~PhysXStaticObject();

	PxRigidStatic* GetRigidStatic() { return rigidStatic; }
	void SetRigidStatic(PxRigidStatic* _rigidStatic) { rigidStatic = _rigidStatic; }
};