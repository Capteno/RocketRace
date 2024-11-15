#include "stdafx.h"
#include "StaticMeshObject.h"
#include "../RenderManager.h"
#include "../PhysXManager.h"

StaticMeshObject::StaticMeshObject() { rigidStatic = nullptr; mesh = nullptr; }

StaticMeshObject::StaticMeshObject(std::unique_ptr<Objet3D> _mesh, PxRigidStatic* _rigidStatic, bool isInBiomeA) {

    rigidStatic = _rigidStatic;
    mesh = std::move(_mesh);

    PxTransform transform = rigidStatic->getGlobalPose();
    XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main droite et physx main gauche
    XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // ????? pas touché svp

    mesh->UpdateMatTranslation(matTrans);
    mesh->UpdateMatRotation(matRotation);

    if (isInBiomeA) {
        RenderManager::GetInstance().AddMeshObject(this);
        PhysXManager::GetInstance().AddStaticObject(this);
    }
}