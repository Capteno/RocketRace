#include "stdafx.h"
#include "DynamicObject.h"

DynamicObject::DynamicObject() { rigidDynamic = nullptr; }

DynamicObject::DynamicObject(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene) {

	// Init GameObject
	transform.p = _transform.p;
	transform.q = _transform.q;

    // Initialisation de l'objet PhysX
    PxRigidDynamic* pCube = pxPhysics->createRigidDynamic(transform);
    if (pCube) {
        PxShape* pCubeShape = pxPhysics->createShape(PxBoxGeometry(PxVec3(size, size, size)), *pxMaterial);
        if (pCubeShape) {
            pCube->attachShape(*pCubeShape);
            pCubeShape->release();
        }
        pxScene->addActor(*pCube);
        rigidDynamic = pCube;
    }
}