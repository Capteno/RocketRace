#pragma once

#include "PhysXObject.h"

class PhysXDynamicObject : public PhysXObject {
protected:
	PxRigidBody* rigidDynamic;

public:
	PhysXDynamicObject();
	PhysXDynamicObject(const PhysXDynamicObject&) = default;
	PhysXDynamicObject& operator=(const PhysXDynamicObject&) = default;
	PhysXDynamicObject(PxRigidBody* rigidDynamic, bool isInBiomeA);
	virtual ~PhysXDynamicObject();

	PxRigidBody* GetRigidDynamic() { return rigidDynamic; }
	void SetRigidDynamic(PxRigidBody* _rigidDynamic) { rigidDynamic = _rigidDynamic; }
};