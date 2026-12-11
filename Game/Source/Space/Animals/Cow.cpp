#include "stdafx.h"
#include "Space/Animals/Cow.h"

#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <cstdlib>
#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	namespace
	{
		std::unique_ptr<Object3D> MakeCowMesh()
		{
			auto m = std::make_unique<MeshObject>(MeshManager::GetInstance().Get("BiomeChaud_Vache.obj", DataPath("Models/BiomeChaud/Animaux/")));
			m->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
			return m;
		}

		PxTransform RandomizeRotation(PxTransform t)
		{
			float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * PxPi * 2.0f;
			const PxQuat randomRotation(randomAngle, t.p.getNormalized());
			t.q = randomRotation * t.q;
			return t;
		}
	}

	Cow::Cow(PxTransform transform, bool isInBiomeA) :
		GameObject(MakeCowMesh(), PhysXManager::GetInstance().CreateBoxRigidDynamic(RandomizeRotation(transform), PxVec3(2.0f, 2.0f, 2.0f), DENSITY_COW, ObjectType::Cow))
	{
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
		SyncMeshFromActor();
	}
} // namespace RocketRace
