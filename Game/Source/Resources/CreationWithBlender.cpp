#include "stdafx.h"
#include "Resources/CreationWithBlender.h"

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/ObjectType.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Resources/OBJLoader.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <cstdlib>
#include <memory>
#include <string>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateGlobalCollidersCooked(OBJLoader& loader, std::string fileName, std::string filePath, ObjectType objectType, bool isSceneQueryNeeded) {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, 0.3f, isSceneQueryNeeded, objectType);

		if (physicsBody.Actor()) {

			PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor());

			std::unique_ptr<MeshObject> pDirectXOBJ = std::make_unique<MeshObject>(loader);
			pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

			return std::make_unique<StaticMeshObject>(std::move(pDirectXOBJ), std::move(physicsBody));
		}
		return nullptr;
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersCooked(OBJLoader& loader, std::string fileName, std::string filePath, float diffScale, ObjectType objectType, bool isSceneQueryNeeded, bool isInBiomeA) {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, diffScale, isSceneQueryNeeded, objectType);

		if (physicsBody.Actor()) {
			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor()); }

			std::unique_ptr<MeshObject> pDirectXOBJ = std::make_unique<MeshObject>(loader);
			pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale));

			return std::make_unique<StaticMeshObject>(std::move(pDirectXOBJ), std::move(physicsBody));
		}
		return nullptr;
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersRectWithQuat(OBJLoader& loader, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, ObjectType objectType, bool isInBiomeA, bool needRotationRandom) {
		const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + addToRadius);
		const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

		PxTransform transform(positionOBJ, rotation);

		if (needRotationRandom) {	// Rotation aléatoire pour plus de réalisme selon certain cas
			float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * PxPi * 2.0f;
			const PxQuat randomRotation(randomAngle, centerToPosOBJ.getNormalized());
			transform.q = randomRotation * transform.q;
		}
		return CreateBiomeCollidersRectWithTransform(loader, transform, size, restitution, objectType, isInBiomeA);
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersRectWithTransform(OBJLoader& loader, PxTransform transform, PxVec3 size, float restitution, ObjectType objectType, bool isInBiomeA) {
		PxRigidStatic* pPhysX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
		if (pPhysX) {
			PxShape* pShapePhysX = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(size.x, size.y, size.z), *PhysXManager::GetInstance().GetMaterial());
			if (pShapePhysX) {
				PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, restitution);
				pShapePhysX->setMaterials(&wallMaterial, 1);
				PxFilterData filterData;
				filterData.word0 = ToIndex(objectType);
				pShapePhysX->setSimulationFilterData(filterData);
				pPhysX->attachShape(*pShapePhysX);
				pShapePhysX->release();
			}

			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysX); }

			std::unique_ptr<MeshObject> pMesh = std::make_unique<MeshObject>(loader);
			//pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));
			pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
			PhysicsBody physicsBody{pPhysX};
			return std::make_unique<StaticMeshObject>(std::move(pMesh), std::move(physicsBody));
		}
		return nullptr;
	}

	std::unique_ptr<DirectXMeshObject> CreationWithBlender::CreateBackSetBlender(OBJLoader& loader, PxVec3 pos) {
		XMMATRIX matTranslation = XMMatrixTranslation(pos.x, pos.y, pos.z);

		std::unique_ptr<MeshObject> pMesh = std::make_unique<MeshObject>(loader);
		pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		pMesh->UpdateMatTranslation(matTranslation);

		return std::make_unique<DirectXMeshObject>(std::move(pMesh));
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersCookedWithQuat(OBJLoader& loader, std::string fileName, std::string filePath, PxQuat quat, float addToRadius, ObjectType objectType, bool isInBiomeA) {
		const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + addToRadius);
		const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

		PxTransform transform(positionOBJ, rotation);

		return CreateBiomeCollidersCookedWithTransform(loader, fileName, filePath, transform, objectType, isInBiomeA);
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersCookedWithTransform(OBJLoader& loader, std::string fileName, std::string filePath, PxTransform transform, ObjectType objectType, bool isInBiomeA) {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateStaticWithCooking(transform, fileName, filePath, 0.3f, true, objectType);
		//PxRigidStatic* pPhysX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
		if (physicsBody.Actor()) {

			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor()); }

			std::unique_ptr<MeshObject> pMesh = std::make_unique<MeshObject>(loader);
			//pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));
			pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

			return std::make_unique<StaticMeshObject>(std::move(pMesh), std::move(physicsBody));
		}
		return nullptr;
	}
} // namespace RocketRace
