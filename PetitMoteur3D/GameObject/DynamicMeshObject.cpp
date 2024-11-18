#include "stdafx.h"
#include "DynamicMeshObject.h"
#include "../PlanetManager.h"
#include "../RenderManager.h"
#include "../PhysXManager.h"

DynamicMeshObject::DynamicMeshObject() { rigidDynamic = nullptr; mesh = nullptr; }

DynamicMeshObject::DynamicMeshObject(std::unique_ptr<Objet3D> _mesh, PxRigidDynamic* _rigidDynamic, SWhenRendSimul::Enum whenRenderSimul) {
    rigidDynamic = _rigidDynamic;
    mesh = std::move(_mesh);

    Update();
}

void DynamicMeshObject::Update() {
    PxTransform transform = rigidDynamic->getGlobalPose();

    XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
    XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, transform.q.w)); // Idem

	mesh->UpdateMatTranslation(matTrans);
	mesh->UpdateMatRotation(matRotation);
}

void DynamicMeshObject::SimulateGravity() {
	if (PlanetManager::GetInstance().GetGravityCenter() != nullptr) {
		PxRigidBody* gravityCenterBody = PlanetManager::GetInstance().GetGravityCenter()->GetRigidDynamic();
		float massCenter = gravityCenterBody->getMass();

		PxVec3 vecOriginToObject = (gravityCenterBody->getGlobalPose().p - rigidDynamic->getGlobalPose().p);
		float distance = vecOriginToObject.magnitudeSquared();

		if (distance > 0) { // On ne veut pas que al force s'applique au centre de gravité lui-même
			float norm = massCenter * rigidDynamic->getMass() * GRAVITY_VALUE;
			auto gravityForce = vecOriginToObject.getNormalized() * norm / distance;
			rigidDynamic->addForce(gravityForce);
		}
	}
}