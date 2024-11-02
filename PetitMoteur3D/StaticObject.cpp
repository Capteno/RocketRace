#include "stdafx.h"
#include "StaticObject.h"

StaticObject::StaticObject() { rigidStatic = nullptr; }

StaticObject::StaticObject(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene) {

    // Init GameObject
    transform.p = _transform.p;
    transform.q = _transform.q;

    // Initialisation de l'objet PhysX
    PxRigidStatic* pCube = pxPhysics->createRigidStatic(transform);
    if (pCube) {
        PxShape* pCubeShape = pxPhysics->createShape(PxBoxGeometry(PxVec3(size, size, size)), *pxMaterial);
        if (pCubeShape) {
            pCube->attachShape(*pCubeShape);
            pCubeShape->release();
        }
        pxScene->addActor(*pCube);
        rigidStatic = pCube;
    }
}