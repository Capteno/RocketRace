#include "stdafx.h"
#include "Space/Animals/Penguin.h"

#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	namespace
	{
		std::unique_ptr<Object3D> MakePenguinMesh(bool hasHat) {
			std::unique_ptr<MeshObject> m;
			if (!hasHat) {
				m = std::make_unique<MeshObject>(MeshManager::GetInstance().Get("BiomeFroid_Penguin.obj", DataPath("Models/BiomeFroid/Animaux/")));
			}
			else {
				m = std::make_unique<MeshObject>(MeshManager::GetInstance().Get("BiomeFroid_PenguinWithHat.obj", DataPath("Models/BiomeFroid/Animaux/")));
			}
			m->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
			return m;
		}
	}

	Penguin::Penguin(PxTransform transform, bool isInBiomeA, bool hasHat) :
		GameObject(MakePenguinMesh(hasHat), PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, PxVec3(1.0f, 1.0f, 1.0f), DENSITY_PENGUIN, ObjectType::Penguin))
	{
		// === Création de la hitbox === //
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
		SyncMeshFromActor();
	}
} // namespace RocketRace
