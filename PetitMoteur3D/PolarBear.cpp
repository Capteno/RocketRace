#include "stdafx.h"
#include "PolarBear.h"

#include "ObjetMesh.h"

#include "ChargeurOBJManager.h"
#include "PhysXManager.h"
#include "VehicleManager.h"

#include "GameObject/TypeObject.h"
#include "Constantes.h"

#include "Box.h"

#include <cmath>

PolarBear::PolarBear(PxTransform transform, bool isInBiomeA) {

	// === Chargement du mesh === //
	std::unique_ptr<ObjetMesh> pPolarBearMesh;
	pPolarBearMesh = std::make_unique<ObjetMesh>(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdPolarBear());

	pPolarBearMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
	mesh = std::move(pPolarBearMesh);

	// === Création de la hitbox === //
	rigidDynamic = PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, PxVec3(2.0f, 2.0f, 2.0f), DENSITY_POLARBEAR, STypeObject::ePolarBear);

	if (rigidDynamic) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*rigidDynamic); }
		rigidDynamic->userData = this;

		// === Calcul des positions max et min à atteindre === //
		posMax = rigidDynamic->getGlobalPose().p.x + distanceDeplacement / 2;
		posMin = rigidDynamic->getGlobalPose().p.x - distanceDeplacement / 2;
	}
}

void PolarBear::Update() {

	// ============== Hurté par la voiture ================ //
	if (isHit) {
		PxVec3 forward = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2().getNormalized();
		float speed = VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed();
		rigidDynamic->addForce(forward * FORCE_POLARBEAR, PxForceMode::eIMPULSE, true);
		isHit = false;
	}

	// ============ Déplacement de l'ours =============== //

	PxTransform transform = rigidDynamic->getGlobalPose();

	XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
	XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // Idem

	mesh->UpdateMatTranslation(matTrans);
	mesh->UpdateMatRotation(matRotation);
}