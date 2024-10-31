#pragma once

#include "GameObject.h"

class ObjectWithPhysx : public GameObject
{
public:
	PxRigidBody* rigidBody;

	ObjectWithPhysx() { rigidBody = nullptr; }
	ObjectWithPhysx(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene) {

		// Init GameObject
		transform.p = _transform.p;
		transform.q = _transform.q;

		// Init Objet physx
		PxRigidDynamic* pCube = nullptr;
		pCube = pxPhysics->createRigidDynamic(transform);
		PxShape* pCubeShape = pxPhysics->createShape(PxBoxGeometry(PxVec3(size, size, size)), *pxMaterial);
		pCube->attachShape(*pCubeShape);
		pCubeShape->release();
		pxScene->addActor(*pCube);
		rigidBody = pCube;
	}

	virtual void Update() {};
};

