#pragma once

#include "PhysXObject.h"
#include "../WhenRendSimul.h"

class PhysXDynamicObject : public PhysXObject {
protected:
	PxRigidBody* rigidDynamic;

public:
	PhysXDynamicObject();
	PhysXDynamicObject(const PhysXDynamicObject&) = default;
	PhysXDynamicObject& operator=(const PhysXDynamicObject&) = default;
	PhysXDynamicObject(PxRigidBody* rigidDynamic, SWhenRendSimul::Enum whenRenderSimul);
	virtual ~PhysXDynamicObject();

	PxRigidBody* GetRigidDynamic() { return rigidDynamic; }
	void SetRigidDynamic(PxRigidBody* _rigidDynamic) { rigidDynamic = _rigidDynamic; }
};