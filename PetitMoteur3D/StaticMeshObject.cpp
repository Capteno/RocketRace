#include "stdafx.h"
#include "StaticMeshObject.h"
#include "RenderManager.h"
#include "PhysicsManager.h"

StaticMeshObject::StaticMeshObject() { rigidStatic = nullptr; mesh = nullptr; }

StaticMeshObject::StaticMeshObject(std::unique_ptr<CObjet3D> _mesh, PxRigidStatic* _rigidStatic) {

    RenderManager::GetInstance().AddMeshObject(this);
    PhysicsManager::GetInstance().AddStaticObject(this);

    // Init GameObject
    transform.p = _rigidStatic->getGlobalPose().p;
    transform.q = _rigidStatic->getGlobalPose().q;
    rigidStatic = _rigidStatic;
    mesh = std::move(_mesh);

    ComputeScale(1.0f, 1.0f, 1.0f);

    XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main droite et physx main gauche
    XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // ????? pas touché svp

    XMMATRIX scaleRotation = XMMatrixMultiply(scale, matRotation);
    XMMATRIX newMatWorld = XMMatrixMultiply(scaleRotation, matTrans);

    mesh->UpdateMatWorld(scale * matRotation * matTrans);
}