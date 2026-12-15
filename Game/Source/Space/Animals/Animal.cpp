#include "stdafx.h"
#include "Space/Animals/Animal.h"

#include "GameObject/Vehicle/VehicleManager.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Utils/Constants.h"

#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	namespace
	{
		std::unique_ptr<Drawable> MakeAnimalMesh(const Mesh& mesh) {
			auto m = std::make_unique<MeshObject>(mesh);
			m->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
			return m;
		}
	}

	Animal::Animal(const Mesh& mesh, PxTransform transform, PxVec3 halfSize, float density, float force, ObjectType objectType, bool isActiveAtStart) :
		GameObject(MakeAnimalMesh(mesh), PhysXManager::GetInstance().CreateBoxRigidDynamic(transform, halfSize, density, objectType)),
		hitForce(force)
	{
		if (physicsBody.Actor())
		{
			if (isActiveAtStart) { PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor()); }
			physicsBody.Actor()->userData = this;
		}
	}

	void Animal::Update() {
		// ============== Hurté par la voiture ================ //
		if (isHit) {
			PxVec3 forward = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().q.getBasisVector2().getNormalized();
			physicsBody.AsDynamic()->addForce(forward * hitForce, PxForceMode::eIMPULSE, true);
			isHit = false;
		}
		SyncDrawableFromActor();
	}
} // namespace RocketRace
