#include "stdafx.h"
#include "ObjectWithPhysxMesh.h"

ObjectWithPhysxMesh::ObjectWithPhysxMesh() { rigidBody = nullptr; mesh = nullptr; }

ObjectWithPhysxMesh::ObjectWithPhysxMesh(float size, PxTransform _transform, PhysXData* pxData, CDispositifD3D11* pDispositif) {

	// Init GameObject
	transform.p = _transform.p;
	transform.q = _transform.q;

    // Initialisation de l'objet PhysX
    PxRigidDynamic* pCube = pxData->pxPhysics->createRigidDynamic(transform);
    if (pCube) {
        PxShape* pCubeShape = pxData->pxPhysics->createShape(PxBoxGeometry(PxVec3(size, size, size)), *pxData->pxMaterial);
        if (pCubeShape) {
            pCube->attachShape(*pCubeShape);
            pCubeShape->release();
        }
        pxData->pxScene->addActor(*pCube);
        rigidBody = pCube; 
    }

    // Initialisation du mesh
    mesh = std::make_unique<CBlocEffet1>(size, size, size, pDispositif);
}

void ObjectWithPhysxMesh::Update() {
	auto newTransform = rigidBody->getGlobalPose();
	mesh->Move(newTransform.p.x - transform.p.x, newTransform.p.y - transform.p.y, newTransform.p.z - transform.p.z);
	transform = newTransform;
};