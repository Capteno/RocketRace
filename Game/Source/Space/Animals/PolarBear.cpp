#include "stdafx.h"
#include "Space/Animals/PolarBear.h"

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
		std::unique_ptr<Object3D> MakePolarBearMesh() {
			auto m = std::make_unique<MeshObject>(MeshManager::GetInstance().Get("BiomeFroid_PolarBear.obj", DataPath("Models/BiomeFroid/Animaux/")));
			m->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
			return m;
		}
	}

	PolarBear::PolarBear(PxTransform transform, bool isInBiomeA) :
		GameObject(MakePolarBearMesh(), PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, PxVec3(3.5f, 2.0f, 2.0f), DENSITY_POLARBEAR, ObjectType::PolarBear))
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

	void PolarBear::Update() {
		// ============== Hurté par la voiture ================ //
		if (isHit) {
			PxVec3 forward = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2().getNormalized();
			physicsBody.AsDynamic()->addForce(forward * FORCE_POLARBEAR, PxForceMode::eIMPULSE, true);
			isHit = false;
		}

		// ============ Déplacement de l'ours =============== //
		SyncMeshFromActor();
	}
} // namespace RocketRace
