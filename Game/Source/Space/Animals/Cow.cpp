#include "stdafx.h"
#include "Space/Animals/Cow.h"

#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Resources/OBJLoaderManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <cstdlib>
#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	Cow::Cow(PxTransform transform, bool isInBiomeA) {

		// === Rotation aléatoire === //
		float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * PxPi * 2.0f;
		const PxQuat randomRotation(randomAngle, transform.p.getNormalized());
		transform.q = randomRotation * transform.q;

		// === Chargement du mesh === //
		std::unique_ptr<MeshObject> pCowMesh = std::make_unique<MeshObject>(*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmCow());
		pCowMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		mesh = std::move(pCowMesh);

		// === Création de la hitbox === //
		physicsBody = PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, PxVec3(2.0f, 2.0f, 2.0f), DENSITY_COW, ObjectType::Cow);
		if (physicsBody.Actor())
		{
			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor()); }
			physicsBody.Actor()->userData = this;

			// === Calcul des positions max et min à atteindre === //
			posMax = physicsBody.Actor()->getGlobalPose().p.x + moveDistance / 2;
			posMin = physicsBody.Actor()->getGlobalPose().p.x - moveDistance / 2;
		}
	}

	void Cow::Update() {

		// ============== Hurté par la voiture ================ //
		if (isHit) {
			PxVec3 forward = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2().getNormalized();
			physicsBody.AsDynamic()->addForce(forward * FORCE_COW, PxForceMode::eIMPULSE, true);
			isHit = false;
		}

		// ============ Déplacement de la vache =============== //

		//float sign = (isGoingToMax == true) ? (1.0f) : (-1.0f);

		//PxTransform current = rigidDynamic->getGlobalPose();
		//PxTransform newTransform;
		//newTransform.p.x = current.p.x + moveDirection.x * vitesse * sign;
		//newTransform.p.y = std::sqrt(std::pow(RADIUS_PLANET, 2) - std::pow(newTransform.p.x - current.p.x,2));
		//newTransform.p.z = current.p.z;
		//newTransform.q = PhysXManager::GetInstance().GetQuaternionWithPos(newTransform.p);
		//rigidDynamic->setGlobalPose(newTransform);

		//if(isGoingToMax)
		//	if (newTransform.p.x >= posMax) { isGoingToMax = false; }
		//else
		//	if (newTransform.p.x <= posMin) { isGoingToMax = true; }

		PxTransform transform = physicsBody.Actor()->getGlobalPose();

		XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
		XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // Idem

		mesh->UpdateMatTranslation(matTrans);
		mesh->UpdateMatRotation(matRotation);
	}
} // namespace RocketRace
