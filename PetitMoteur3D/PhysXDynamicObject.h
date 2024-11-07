#pragma once

#include "PhysXObject.h"

class PhysXDynamicObject : public PhysXObject
{
protected:
	PxRigidDynamic* rigidDynamic;

public:
	PhysXDynamicObject() { rigidDynamic = nullptr; }
	PhysXDynamicObject(const PhysXDynamicObject&) = default;
	PhysXDynamicObject& operator=(const PhysXDynamicObject&) = default;
	PhysXDynamicObject(PxRigidDynamic* rigidDynamic);

	PxRigidDynamic* GetRigidDynamic() { return rigidDynamic; }
	void SetRigidDynamic(PxRigidDynamic* _rigidDynamic) { rigidDynamic = _rigidDynamic; }
};