#pragma once

#include "GameObject.h"

class ObjectWithPhysx : public GameObject
{
private:
	PxRigidBody* rigidBody;

public:
	ObjectWithPhysx();
	ObjectWithPhysx(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene);

	PxRigidBody* GetRigidBody() { return rigidBody; }
	void SetRigidBody(PxRigidBody* _rigidBody) { rigidBody = _rigidBody; }

	virtual void Update() {};
};

