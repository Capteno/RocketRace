#pragma once

#include "GameObject/PhysXObject.h"

class PhysXStaticObject : public PhysXObject {
protected:
	PxRigidStatic* rigidStatic;

public:
	PhysXStaticObject() noexcept;
	PhysXStaticObject(const PhysXStaticObject&) = default;
	PhysXStaticObject& operator=(const PhysXStaticObject&) = default;
	PhysXStaticObject(PxRigidStatic* _rigidStatic) noexcept;
	virtual ~PhysXStaticObject();

	PxRigidStatic* GetRigidStatic() noexcept { return rigidStatic; }
	void SetRigidStatic(PxRigidStatic* _rigidStatic) noexcept { rigidStatic = _rigidStatic; }
};