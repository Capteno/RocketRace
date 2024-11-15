#include "stdafx.h"
#include "DynamicMeshObject.h"
#include "../RenderManager.h"
#include "../PhysXManager.h"

DynamicMeshObject::DynamicMeshObject() { rigidDynamic = nullptr; mesh = nullptr; }

DynamicMeshObject::DynamicMeshObject(std::unique_ptr<Objet3D> _mesh, PxRigidDynamic* _rigidDynamic, bool isInBiomeA) {
    rigidDynamic = _rigidDynamic;
    mesh = std::move(_mesh);

    Update();

    if (isInBiomeA) {
        RenderManager::GetInstance().AddMeshObject(this);
        PhysXManager::GetInstance().AddDynamicObject(this);
    }
}

void DynamicMeshObject::Update() {
    PxTransform transform = rigidDynamic->getGlobalPose();

    XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
    XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, transform.q.w)); // Idem

	mesh->UpdateMatTranslation(matTrans);
	mesh->UpdateMatRotation(matRotation);
}