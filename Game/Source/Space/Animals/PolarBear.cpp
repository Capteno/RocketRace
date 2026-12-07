#include "stdafx.h"
#include "Space/Animals/PolarBear.h"

#include "GameObject/ObjectType.h"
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
		physicsBody = PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, PxVec3(3.5f, 2.0f, 2.0f), DENSITY_POLARBEAR, ObjectType::PolarBear);

		if (physicsBody.Actor())
		{
			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor()); }
			physicsBody.Actor()->userData = this;

			// === Calcul des positions max et min à atteindre === //
			posMax = physicsBody.Actor()->getGlobalPose().p.x + moveDistance / 2;
			posMin = physicsBody.Actor()->getGlobalPose().p.x - moveDistance / 2;
		}
	}

	void PolarBear::Update() {

		// ============== Hurté par la voiture ================ //
		if (isHit) {
			PxVec3 forward = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2().getNormalized();
			physicsBody.AsDynamic()->addForce(forward * FORCE_POLARBEAR, PxForceMode::eIMPULSE, true);
			isHit = false;
		}

		// ============ Déplacement de l'ours =============== //

		PxTransform transform = physicsBody.Actor()->getGlobalPose();

		XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
		XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // Idem

		mesh->UpdateMatTranslation(matTrans);
		mesh->UpdateMatRotation(matRotation);
	}
} // namespace RocketRace
