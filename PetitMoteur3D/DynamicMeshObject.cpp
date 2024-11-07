#include "stdafx.h"
#include "DynamicMeshObject.h"
#include "RenderManager.h"

DynamicMeshObject::DynamicMeshObject() { rigidDynamic = nullptr; mesh = nullptr; }

DynamicMeshObject::DirectXMeshObject(std::unique_ptr<CObjet3D> _mesh) {
    mesh = std::move(_mesh);
    RenderManager::AddMeshObject(this);
}

DynamicMeshObject::DynamicMeshObject(std::unique_ptr<CObjet3D> _mesh, PxRigidDynamic* _rigidDynamic) {
    RenderManager::AddMeshObject(this);
    PhysicsManager::AddDynamicObject(this);

    transform.p = _rigidDynamic->getGlobalPose().p;
    transform.q = _rigidDynamic->getGlobalPose().q;
    rigidDynamic = _rigidDynamic;
    mesh = std::move(_mesh);
    ComputeScale(1.0f, 1.0f, 1.0f);
    Update();
}

void DynamicMeshObject::Update() {
    transform = rigidDynamic->getGlobalPose();

    XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main droite et physx main gauche
    XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // ????? pas touché svp

    XMMATRIX scaleRotation = XMMatrixMultiply(scale, matRotation);
    XMMATRIX newMatWorld = XMMatrixMultiply(scaleRotation, matTrans);

    mesh->UpdateMatWorld(scale * matRotation * matTrans);
}