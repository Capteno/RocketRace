#pragma once

#include "PhysXObject.h"

class PhysXStaticObject : public PhysXObject
{
protected:
	PxRigidStatic* rigidStatic;

public:
	PhysXStaticObject() { rigidStatic = nullptr; }
	PhysXStaticObject(const PhysXStaticObject&) = default;
	PhysXStaticObject& operator=(const PhysXStaticObject&) = default;
	PhysXStaticObject(PxRigidDynamic* rigidStatic);

	PxRigidStatic* GetRigidDynamic() { return rigidStatic; }
	void SetRigidDynamic(PxRigidStatic* _rigidStatic) { rigidStatic = _rigidStatic; }
};