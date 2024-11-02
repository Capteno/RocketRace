#pragma once

#include "GameObject.h"


//==========Static, has physics, but no render===============
class StaticObject : public GameObject
{
private:
	PxRigidStatic* rigidStatic;

public:
	StaticObject();
	StaticObject(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene);

	PxRigidStatic* GetRigidStatic() { return rigidStatic; }
	void SetRigidStatic(PxRigidStatic* _rigidStatic) { rigidStatic = _rigidStatic; }

	virtual void Update() {};
};

