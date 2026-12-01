#pragma once

#include "GameObject/PhysXObject.h"

class PhysXDynamicObject : public PhysXObject {
protected:
	PxRigidBody* rigidDynamic;

public:
	PhysXDynamicObject() noexcept;
	PhysXDynamicObject(const PhysXDynamicObject&) = default;
	PhysXDynamicObject& operator=(const PhysXDynamicObject&) = default;
	PhysXDynamicObject(PxRigidBody* rigidDynamic) noexcept;
	virtual ~PhysXDynamicObject();

	PxRigidBody* GetRigidDynamic() noexcept { return rigidDynamic; }
	void SetRigidDynamic(PxRigidBody* _rigidDynamic) noexcept { rigidDynamic = _rigidDynamic; }
};