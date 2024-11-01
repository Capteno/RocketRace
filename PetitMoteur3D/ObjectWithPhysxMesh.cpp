#include "stdafx.h"
#include "ObjectWithPhysxMesh.h"

ObjectWithPhysxMesh::ObjectWithPhysxMesh() { rigidBody = nullptr; mesh = nullptr; }

ObjectWithPhysxMesh::ObjectWithPhysxMesh(float size, PxTransform _transform, PxPhysics* pxPhysics, PxMaterial* pxMaterial, PxScene* pxScene, CDispositifD3D11* pDispositif) {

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