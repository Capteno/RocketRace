#pragma once

#include "GameObject.h"

//==========Dynamic, has physics, but no render===============
class DynamicObject : public GameObject
{
private:
	PxRigidDynamic* rigidDynamic;

public:
	DynamicObject();
	DynamicObject(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene);

	PxRigidDynamic* GetRigidDynamic() { return rigidDynamic; }
	void SetRigidDynamic(PxRigidDynamic* _rigidDynamic) { rigidDynamic = _rigidDynamic; }

	virtual void Update() {};
};
