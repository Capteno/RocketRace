#include "stdafx.h"
#include "Ressource/CreationWithBlender.h"

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/TypeObject.h"
#include "MeshObject/ObjetMesh.h"
#include "PhysX/PhysXManager.h"
#include "Ressource/ChargeurOBJ.h"
#include "Utils/Constantes.h"

#include <PxPhysicsAPI.h>

#include <cstdlib>
#include <memory>
#include <string>

using namespace DirectX;
using namespace physx;

namespace PM3D
{
	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateGlobalCollidersCooked(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isSceneQueryNeeded) {
		PxRigidStatic* pPhysXOBJ = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, 0.3f, isSceneQueryNeeded, typeObject);

		if (pPhysXOBJ != nullptr) {

			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXOBJ);

			std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeur);
			pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

			return std::make_unique<StaticMeshObject>(std::move(pDirectXOBJ), pPhysXOBJ);
		}
		return nullptr;
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersCooked(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, float diffScale, STypeObject::Enum typeObject, bool isSceneQueryNeeded, bool isInBiomeA) {
		PxRigidStatic* pPhysXOBJ = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, diffScale, isSceneQueryNeeded, typeObject);

		if (pPhysXOBJ != nullptr) {
			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysXOBJ); }

			std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeur);
			pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale));

			return std::make_unique<StaticMeshObject>(std::move(pDirectXOBJ), pPhysXOBJ);
		}
		return nullptr;
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersRectWithQuat(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom) {
		const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + addToRadius);
		const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

		PxTransform transform(positionOBJ, rotation);

		if (needRotationRandom) {	// Rotation aléatoire pour plus de réalisme selon certain cas
			float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * PxPi * 2.0f;
			const PxQuat randomRotation(randomAngle, centerToPosOBJ.getNormalized());
			transform.q = randomRotation * transform.q;
		}
		return CreateBiomeCollidersRectWithTransform(chargeur, transform, size, restitution, typeObject, isInBiomeA);
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersRectWithTransform(ChargeurOBJ& chargeur, PxTransform transform, PxVec3 size, float restitution, STypeObject::Enum typeObject, bool isInBiomeA) {
		PxRigidStatic* pPhysX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
		if (pPhysX) {
			PxShape* pShapePhysX = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(size.x, size.y, size.z), *PhysXManager::GetInstance().GetMaterial());
			if (pShapePhysX) {
				PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, restitution);
				pShapePhysX->setMaterials(&wallMaterial, 1);
				PxFilterData filterData;
				filterData.word0 = typeObject;
				pShapePhysX->setSimulationFilterData(filterData);
				pPhysX->attachShape(*pShapePhysX);
				pShapePhysX->release();
			}

			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysX); }

			std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur);
			//pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));
			pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

			return std::make_unique<StaticMeshObject>(std::move(pMesh), pPhysX);
		}
		return nullptr;
	}

	std::unique_ptr<DirectXMeshObject> CreationWithBlender::CreateBackSetBlender(ChargeurOBJ& chargeur, PxVec3 pos) {
		XMMATRIX matTranslation = XMMatrixTranslation(pos.x, pos.y, pos.z);

		std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur);
		pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		pMesh->UpdateMatTranslation(matTranslation);

		return std::make_unique<DirectXMeshObject>(std::move(pMesh));
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersCookedWithQuat(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, PxQuat quat, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA) {
		const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + addToRadius);
		const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

		PxTransform transform(positionOBJ, rotation);

		return CreateBiomeCollidersCookedWithTransform(chargeur, fileName, filePath, transform, typeObject, isInBiomeA);
	}

	std::unique_ptr<StaticMeshObject> CreationWithBlender::CreateBiomeCollidersCookedWithTransform(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, PxTransform transform, STypeObject::Enum typeObject, bool isInBiomeA) {
		PxRigidStatic* pPhysX = PhysXManager::GetInstance().CreateStaticWithCooking(transform, fileName, filePath, 0.3f, true, typeObject);
		//PxRigidStatic* pPhysX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
		if (pPhysX) {

			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysX); }

			std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur);
			//pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));
			pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

			return std::make_unique<StaticMeshObject>(std::move(pMesh), pPhysX);
		}
		return nullptr;
	}
} // namespace PM3D
