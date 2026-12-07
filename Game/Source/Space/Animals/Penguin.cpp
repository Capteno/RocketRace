#include "stdafx.h"
#include "Space/Animals/Penguin.h"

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
	Penguin::Penguin(PxTransform transform, bool isInBiomeA, bool withHat) {

		// === Chargement du mesh === //
		std::unique_ptr<MeshObject> pPenguinMesh;
		if (!withHat) {
			pPenguinMesh = std::make_unique<MeshObject>(*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdPenguin());
		}
		else {
			pPenguinMesh = std::make_unique<MeshObject>(*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdPenguinWithHat());
		}
			//std::unique_ptr<Box> pPenguinMesh = std::make_unique<Box>(1.0f,1.0f,1.0f);
		pPenguinMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		mesh = std::move(pPenguinMesh);

		// === Création de la hitbox === //
		physicsBody = PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, PxVec3(1.0f, 1.0f, 1.0f), DENSITY_PENGUIN, ObjectType::Penguin);

		if (physicsBody.Actor())
		{
			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor()); }
			physicsBody.Actor()->userData = this;

			// === Calcul des positions max et min à atteindre === //
			posMax = physicsBody.Actor()->getGlobalPose().p.x + moveDistance / 2;
			posMin = physicsBody.Actor()->getGlobalPose().p.x - moveDistance / 2;
		}
	}

	void Penguin::Update() {

		// ============== Hurté par la voiture ================ //
		if (isHit) {
			PxVec3 forward = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2().getNormalized();
			physicsBody.AsDynamic()->addForce(forward * FORCE_PENGUIN, PxForceMode::eIMPULSE, true);
			isHit = false;
		}

		// ============ Déplacement du Penguin =============== //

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
