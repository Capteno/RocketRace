#include "stdafx.h"
#include "Space/Animaux/Penguin.h"

#include "GameObject/TypeObject.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "MeshObject/ObjetMesh.h"
#include "PhysX/PhysXManager.h"
#include "Ressource/ChargeurOBJManager.h"
#include "Utils/Constantes.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;

namespace PM3D
{
	Penguin::Penguin(PxTransform transform, bool isInBiomeA, bool withHat) {

		// === Chargement du mesh === //
		std::unique_ptr<ObjetMesh> pPenguinMesh;
		if (!withHat) {
			pPenguinMesh = std::make_unique<ObjetMesh>(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdPenguin());
		}
		else {
			pPenguinMesh = std::make_unique<ObjetMesh>(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdPenguinWithHat());
		}
			//std::unique_ptr<Box> pPenguinMesh = std::make_unique<Box>(1.0f,1.0f,1.0f);
		pPenguinMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		mesh = std::move(pPenguinMesh);

		// === Création de la hitbox === //
		rigidDynamic = PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, PxVec3(1.0f, 1.0f, 1.0f), DENSITY_PENGUIN, STypeObject::ePenguin);

		if (rigidDynamic) {
			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*rigidDynamic); }
			rigidDynamic->userData = this;

			// === Calcul des positions max et min à atteindre === //
			posMax = rigidDynamic->getGlobalPose().p.x + distanceDeplacement / 2;
			posMin = rigidDynamic->getGlobalPose().p.x - distanceDeplacement / 2;
		}
	}

	void Penguin::Update() {

		// ============== Hurté par la voiture ================ //
		if (isHit) {
			PxVec3 forward = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2().getNormalized();
			rigidDynamic->addForce(forward * FORCE_PENGUIN, PxForceMode::eIMPULSE, true);
			isHit = false;
		}

		// ============ Déplacement du Penguin =============== //

		//float sign = (isGoingToMax == true) ? (1.0f) : (-1.0f);

		//PxTransform current = rigidDynamic->getGlobalPose();
		//PxTransform newTransform;
		//newTransform.p.x = current.p.x + directionDeplacement.x * vitesse * sign;
		//newTransform.p.y = std::sqrt(std::pow(RADIUS_PLANET, 2) - std::pow(newTransform.p.x - current.p.x,2));
		//newTransform.p.z = current.p.z;
		//newTransform.q = PhysXManager::GetInstance().GetQuaternionWithPos(newTransform.p);
		//rigidDynamic->setGlobalPose(newTransform);

		//if(isGoingToMax)
		//	if (newTransform.p.x >= posMax) { isGoingToMax = false; }
		//else
		//	if (newTransform.p.x <= posMin) { isGoingToMax = true; }

		PxTransform transform = rigidDynamic->getGlobalPose();

		XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
		XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // Idem

		mesh->UpdateMatTranslation(matTrans);
		mesh->UpdateMatRotation(matRotation);
	}
} // namespace PM3D
