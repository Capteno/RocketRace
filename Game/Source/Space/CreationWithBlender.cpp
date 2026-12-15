#include "stdafx.h"
#include "Space/CreationWithBlender.h"

#include "GameObject/ObjectType.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Space/PlanetPlacement.h"
#include "Utils/Constants.h"
#include "Utils/Random.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <string>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =========================================================== COLLISIONS CUITES (COOKING) ============================================================ //
	// ==================================================================================================================================================== //

	std::unique_ptr<GameObject> CreationWithBlender::CreateGlobalCollidersCooked(const Mesh& mesh, std::string fileName, std::string filePath, ObjectType objectType, bool isSceneQueryNeeded) {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, 0.3f, isSceneQueryNeeded, objectType);

		if (physicsBody.Actor()) {
			PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor());

			std::unique_ptr<MeshObject> meshObject = std::make_unique<MeshObject>(mesh);
			meshObject->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

			return std::make_unique<GameObject>(std::move(meshObject), std::move(physicsBody));
		}

		return nullptr;
	}

	std::unique_ptr<GameObject> CreationWithBlender::CreateBiomeCollidersCooked(const Mesh& mesh, std::string fileName, std::string filePath, float diffScale, ObjectType objectType, bool isSceneQueryNeeded, bool isActiveAtStart) {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, diffScale, isSceneQueryNeeded, objectType);

		if (physicsBody.Actor()) {
			if (isActiveAtStart) {
				PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor());
			}

			std::unique_ptr<MeshObject> meshObject = std::make_unique<MeshObject>(mesh);
			meshObject->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale));

			return std::make_unique<GameObject>(std::move(meshObject), std::move(physicsBody));
		}

		return nullptr;
	}

	std::unique_ptr<GameObject> CreationWithBlender::CreateBiomeCollidersCookedWithQuat(const Mesh& mesh, std::string fileName, std::string filePath, PxQuat quat, float addToRadius, ObjectType objectType, bool isActiveAtStart) {
		return CreateBiomeCollidersCookedWithTransform(mesh, fileName, filePath, SurfaceTransform(quat, addToRadius), objectType, isActiveAtStart);
	}

	std::unique_ptr<GameObject> CreationWithBlender::CreateBiomeCollidersCookedWithTransform(const Mesh& mesh, std::string fileName, std::string filePath, PxTransform transform, ObjectType objectType, bool isActiveAtStart) {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateStaticWithCooking(transform, fileName, filePath, 0.3f, true, objectType);

		if (physicsBody.Actor()) {
			if (isActiveAtStart) {
				PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor());
			}

			std::unique_ptr<MeshObject> meshObject = std::make_unique<MeshObject>(mesh);
			meshObject->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

			return std::make_unique<GameObject>(std::move(meshObject), std::move(physicsBody));
		}

		return nullptr;
	}

	// ==================================================================================================================================================== //
	// =============================================================== COLLISIONS EN BOÎTE ================================================================ //
	// ==================================================================================================================================================== //

	std::unique_ptr<GameObject> CreationWithBlender::CreateBiomeCollidersRectWithQuat(const Mesh& mesh, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, ObjectType objectType, bool isActiveAtStart, bool hasRandomRotation) {
		PxTransform transform = SurfaceTransform(quat, addToRadius);

		// Rotation aléatoire autour de la normale pour varier l'aspect des objets
		if (hasRandomRotation) {
			const float randomAngle = Random::Float(0.0f, 2.0f * PxPi);
			const PxQuat randomRotation(randomAngle, transform.p.getNormalized());
			transform.q = randomRotation * transform.q;
		}

		return CreateBiomeCollidersRectWithTransform(mesh, transform, size, restitution, objectType, isActiveAtStart);
	}

	std::unique_ptr<GameObject> CreationWithBlender::CreateBiomeCollidersRectWithTransform(const Mesh& mesh, PxTransform transform, PxVec3 size, float restitution, ObjectType objectType, bool isActiveAtStart) {
		PxRigidStatic* physX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);

		if (physX) {
			PxShape* shapePhysX = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(size.x, size.y, size.z), *PhysXManager::GetInstance().GetMaterial());

			if (shapePhysX) {
				PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, restitution);
				shapePhysX->setMaterials(&wallMaterial, 1);
				wallMaterial->release();

				PxFilterData filterData;
				filterData.word0 = ToIndex(objectType);
				shapePhysX->setSimulationFilterData(filterData);
				physX->attachShape(*shapePhysX);
				shapePhysX->release();
			}

			if (isActiveAtStart) {
				PhysXManager::GetInstance().GetScene()->addActor(*physX);
			}

			std::unique_ptr<MeshObject> meshObject = std::make_unique<MeshObject>(mesh);
			meshObject->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

			PhysicsBody physicsBody{ physX };
			return std::make_unique<GameObject>(std::move(meshObject), std::move(physicsBody));
		}

		return nullptr;
	}
} // namespace RocketRace
