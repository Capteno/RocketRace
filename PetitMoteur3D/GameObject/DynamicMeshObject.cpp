#include "stdafx.h"
#include "DynamicMeshObject.h"
#include "../PlanetManager.h"
#include "../RenderManager.h"
#include "../PhysXManager.h"

DynamicMeshObject::DynamicMeshObject() { rigidDynamic = nullptr; mesh = nullptr; }

DynamicMeshObject::DynamicMeshObject(std::unique_ptr<Objet3D> _mesh, PxRigidDynamic* _rigidDynamic) {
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
	if (this != SpaceManager::GetInstance().GetStorm()) {	// On ne veut pas appliquer la gravité à la tempête

		PxVec3 vecOriginToObject = (INIT_TRANSFORM_PLANET.p - rigidDynamic->getGlobalPose().p);
		float distance = vecOriginToObject.magnitudeSquared();

		float norm = MASS_GRAVITY_CENTER * rigidDynamic->getMass() * GRAVITY_VALUE;
		auto gravityForce = vecOriginToObject.getNormalized() * norm / (RADIUS_PLANET* RADIUS_PLANET);
		rigidDynamic->addForce(gravityForce);
	}
}