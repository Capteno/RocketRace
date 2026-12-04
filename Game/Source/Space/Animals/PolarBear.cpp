#include "stdafx.h"
#include "Space/Animals/PolarBear.h"

#include "GameObject/TypeObject.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Resources/OBJLoaderManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	PolarBear::PolarBear(PxTransform transform, bool isInBiomeA) {

		// === Chargement du mesh === //
		std::unique_ptr<MeshObject> pPolarBearMesh;
		pPolarBearMesh = std::make_unique<MeshObject>(*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdPolarBear());

		pPolarBearMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		mesh = std::move(pPolarBearMesh);

		// === Création de la hitbox === //
		rigidDynamic = PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, PxVec3(3.5f, 2.0f, 2.0f), DENSITY_POLARBEAR, STypeObject::ePolarBear);

		if (rigidDynamic) {
			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*rigidDynamic); }
			rigidDynamic->userData = this;

			// === Calcul des positions max et min à atteindre === //
			posMax = rigidDynamic->getGlobalPose().p.x + moveDistance / 2;
			posMin = rigidDynamic->getGlobalPose().p.x - moveDistance / 2;
		}
	}

	void PolarBear::Update() {

		// ============== Hurté par la voiture ================ //
		if (isHit) {
			PxVec3 forward = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2().getNormalized();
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
} // namespace RocketRace
