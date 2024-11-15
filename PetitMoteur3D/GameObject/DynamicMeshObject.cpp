#include "stdafx.h"
#include "DynamicMeshObject.h"
#include "../RenderManager.h"
#include "../PhysXManager.h"

DynamicMeshObject::DynamicMeshObject() { rigidDynamic = nullptr; mesh = nullptr; }

DynamicMeshObject::DynamicMeshObject(std::unique_ptr<Objet3D> _mesh, PxRigidDynamic* _rigidDynamic, SWhenRendSimul::Enum whenRenderSimul) {
    rigidDynamic = _rigidDynamic;
    mesh = std::move(_mesh);

    Update();

    if (whenRenderSimul == SWhenRendSimul::eAlwaysRendSimul) {
        RenderManager::GetInstance().AddMeshAlwaysRendered(this);
        PhysXManager::GetInstance().AddDynamicAlwaysSimulated(this);
    }
    else if (whenRenderSimul == SWhenRendSimul::eRendSimulBiomeA) {
        RenderManager::GetInstance().AddMeshCurrentBiome(this);
        PhysXManager::GetInstance().AddDynamicCurrentBiome(this);
    }
}

void DynamicMeshObject::Update() {
    PxTransform transform = rigidDynamic->getGlobalPose();

    XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
    XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, transform.q.w)); // Idem

	mesh->UpdateMatTranslation(matTrans);
	mesh->UpdateMatRotation(matRotation);
}