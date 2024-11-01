#include "stdafx.h"
#include "ObjectWithPhysxMesh.h"

ObjectWithPhysxMesh::ObjectWithPhysxMesh() { rigidBody = nullptr; mesh = nullptr; }

ObjectWithPhysxMesh::ObjectWithPhysxMesh(PhysXData* pxData, std::unique_ptr<CObjet3D> _mesh, PxRigidBody* rb, CDispositifD3D11* pDispositif) {

	// Init GameObject
	transform.p = rb->getGlobalPose().p;
	transform.q = rb->getGlobalPose().q;
    // Initialisation de l'objet PhysX
    /*PxRigidDynamic* pCube = pxData->pxPhysics->createRigidDynamic(transform);
    if (pCube) {
        PxShape* pCubeShape = pxData->pxPhysics->createShape(PxBoxGeometry(PxVec3(size, size, size)), *pxData->pxMaterial);
        if (pCubeShape) {
            pCube->attachShape(*pCubeShape);
            pCubeShape->release();
        }
        pxData->pxScene->addActor(*pCube);
        rigidBody = pCube;
    }*/
    rigidBody = rb;

    // Initialisation du 
    mesh = std::move(_mesh);
}
//trouver une alternative =========================================================
ObjectWithPhysxMesh::ObjectWithPhysxMesh(PhysXData* pxData, std::unique_ptr<CTerrain> _mesh, PxRigidBody* rb, CDispositifD3D11* pDispositif) {

    // Init GameObject
    transform.p = rb->getGlobalPose().p;
    transform.q = rb->getGlobalPose().q;
    // Initialisation de l'objet PhysX
    /*PxRigidDynamic* pCube = pxData->pxPhysics->createRigidDynamic(transform);
    if (pCube) {
        PxShape* pCubeShape = pxData->pxPhysics->createShape(PxBoxGeometry(PxVec3(size, size, size)), *pxData->pxMaterial);
        if (pCubeShape) {
            pCube->attachShape(*pCubeShape);
            pCubeShape->release();
        }
        pxData->pxScene->addActor(*pCube);
        rigidBody = pCube;
    }*/
    rigidBody = rb;
    // Initialisation du 
    mesh = std::move(_mesh);
}

void ObjectWithPhysxMesh::Update() {
	auto newTransform = rigidBody->getGlobalPose();
	mesh->Move(newTransform.p.x - transform.p.x, newTransform.p.y - transform.p.y, newTransform.p.z - transform.p.z);
	transform = newTransform;
};