#include "stdafx.h"
#include "StaticMeshObject.h"

StaticMeshObject::StaticMeshObject() { rigidStatic = nullptr; mesh = nullptr; }

StaticMeshObject::StaticMeshObject(PhysXData* pxData, std::unique_ptr<CObjet3D> _mesh, PxRigidStatic* rb, CDispositifD3D11* pDispositif) {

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
        rigidDynamic = pCube;
    }*/
    rigidStatic = rb;

    // Initialisation du 
    mesh = std::move(_mesh);
}
//trouver une alternative =========================================================
StaticMeshObject::StaticMeshObject(PhysXData* pxData, std::unique_ptr<CTerrain> _mesh, PxRigidStatic* rb, CDispositifD3D11* pDispositif) {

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
        rigidDynamic = pCube;
    }*/
    rigidStatic = rb;
    // Initialisation du 
    mesh = std::move(_mesh);
}

void StaticMeshObject::Update() {
    auto newTransform = rigidStatic->getGlobalPose();
    mesh->Move(newTransform.p.x - transform.p.x, newTransform.p.y - transform.p.y, newTransform.p.z - transform.p.z);
    transform = newTransform;
};