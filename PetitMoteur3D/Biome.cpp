#include "stdafx.h"
#include "Biome.h"

#include <fstream>
#include <sstream>
#include <cstdlib>  
#include <ctime> 

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "TextureManager.h"
#include "ChargeurOBJManager.h"
#include "MoteurWindows.h"

#include "Box.h"

// ==================================================================================================================================================== //
// ====================================================================== CREATION ==================================================================== //
// ==================================================================================================================================================== //

void Biome::CreateCollidersCookedBlender(ChargeurOBJ& chargeur,std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isInBiomeA) {
	PxRigidStatic* pPhysXOBJ = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, false, typeObject);

	if (pPhysXOBJ != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysXOBJ); }

		std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeur);
		pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		colliders.push_back(new StaticMeshObject(std::move(pDirectXOBJ), pPhysXOBJ));
	}
}

void Biome::CreateCollidersPhysXBlenderWithQuat(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom) {

	const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
	const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + addToRadius);
	const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

	PxTransform transform(positionOBJ, rotation);

	if (needRotationRandom) {	// Rotation aléatoire pour plus de réalisme selon certain cas
		float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * PxPi * 2.0f;
		const PxQuat randomRotation(randomAngle, centerToPosOBJ.getNormalized());
		transform.q = randomRotation * transform.q;
	}

	CreateCollidersPhysXBlenderWithTransform(chargeur, transform, size, restitution, typeObject, isInBiomeA);
}

void Biome::CreateCollidersPhysXBlenderWithTransform(ChargeurOBJ& chargeur, PxTransform transform, PxVec3 size, float restitution, STypeObject::Enum typeObject, bool isInBiomeA) {
	PxRigidStatic* pPhysX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
	if (pPhysX) {
		PxShape* pShapePhysX = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(size.x, size.y, size.z), *PhysXManager::GetInstance().GetMaterial());
		if (pShapePhysX) {
			PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, restitution);
			pShapePhysX->setMaterials(&wallMaterial, 1);
			PxFilterData sphereRigidStaticFilterData;
			sphereRigidStaticFilterData.word0 = typeObject;
			pShapePhysX->setSimulationFilterData(sphereRigidStaticFilterData);
			pPhysX->attachShape(*pShapePhysX);
			pShapePhysX->release();
		}

		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysX); }

		std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur); 
		pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

		colliders.push_back(new StaticMeshObject(std::move(pMesh), pPhysX));
	}
}

void Biome::CreateBackSetBlender(ChargeurOBJ& chargeur, PxVec3 pos) {
	XMMATRIX matTranslation = XMMatrixTranslation(pos.x, pos.y, pos.z);

	std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur);
	pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET*100, RADIUS_PLANET * 100, RADIUS_PLANET * 100));
	pMesh->UpdateMatTranslation(matTranslation);

	backSets.push_back(new DirectXMeshObject(std::move(pMesh)));
}

void Biome::CreateRandomHerbe() {

	std::srand(static_cast<unsigned>(std::time(nullptr)));

	const float theta = acosf(-1.0f + 2.0f * (rand() / static_cast<float>(RAND_MAX)));	// Theta : [0, π]
	const float phi = 2.0f * XM_PI * (rand() / static_cast<float>(RAND_MAX));			// Phi	 : [0, 2π]

	// Conversion en coordonnées cartésiennes
	const float x = RADIUS_PLANET * sinf(theta) * cosf(phi);
	const float y = RADIUS_PLANET * sinf(theta) * sinf(phi);
	const float z = RADIUS_PLANET * cosf(theta);

	CreateBackSetBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHerbe(),PxVec3(x, y, z));
}

void Biome::CreateBoost(PxTransform transform, bool isInBiomeA) {
	PxRigidStatic* pBoostPX = PhysXManager::GetInstance().CreateBoxRigidStatic(transform, PxVec3(X_BOX_TRIGGER, Y_BOX_TRIGGER + 3.0f, Z_BOX_TRIGGER), true, STypeObject::eTriggerBoost); // (1.0f, 1.0f, 1.0f) sinon petit bug dans le sol

	if (pBoostPX != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pBoostPX); }

		std::unique_ptr<ObjetMesh> pBoostDX = std::make_unique<ObjetMesh>(*ChargeurOBJManager::GetInstance().GetChargeurOBJBoost());
		pBoostDX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

		StaticMeshObject* pBoost = new StaticMeshObject(std::move(pBoostDX), pBoostPX);
		pBoostPX->userData = pBoost;

		visTriggers.push_back(pBoost);
	}
}

void Biome::CreateMysterieBox(PxTransform transform, bool isInBiomeA) {
	PxRigidStatic* pMysterieBoxPX = PhysXManager::GetInstance().CreateBoxRigidStatic(transform, PxVec3(X_BOX_TRIGGER, Y_BOX_TRIGGER + 3.0f, Z_BOX_TRIGGER), true, STypeObject::eTriggerMysterieBox); // (1.0f, 1.0f, 1.0f) sinon petit bug dans le sol

	if (pMysterieBoxPX != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pMysterieBoxPX); }

		std::unique_ptr<Box> pMysterieBoxDX = std::make_unique<Box>(1.0f, 4.0f, 1.0f);
		pMysterieBoxDX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

		StaticMeshObject* pMysterieBox = new StaticMeshObject(std::move(pMysterieBoxDX), pMysterieBoxPX);
		pMysterieBoxPX->userData = pMysterieBox;

		visTriggers.push_back(pMysterieBox);
	}
}

// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //

void Biome::SimulateGravity() {
	for (auto& animal : animals) {
		animal->SimulateGravity();
	}
}

void Biome::RemoveAllActorsFromPhysXScene() {
	PxScene* pScene = PhysXManager::GetInstance().GetScene();

	// Faire une méthode pour avoir tous les acteurs dynamiques et statiques
	PxU32 nbActors = pScene->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC);
	std::vector<PxRigidActor*> actors(nbActors);
	pScene->getActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), nbActors);

	for (auto& actor : actors) {
		if (actor != VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()	&&		
			actor != PlanetManager::GetInstance().GetSphere()->GetRigidStatic()		&&		
			actor != PlanetManager::GetInstance().GetMountains()->GetRigidStatic()	&&	
			actor != CameraManager::GetInstance().GetCameraToRemove()				&& 
			actor != SpaceManager::GetInstance().GetStorm()->GetRigidStatic())		{
			pScene->removeActor(*actor);
		}
	}
}

void Biome::AddDynamicsActorsToPhysXScene() {
	for (auto& animal : animals) { 
		PhysXManager::GetInstance().GetScene()->addActor(*animal->GetRigidDynamic()); 
	}
}

void Biome::UpdateStaticActorsFromPhysXScene() {
	RemoveStaticActorsFromPhysXScene();
	AddStaticActorsToPhysXScene();
}

void Biome::RemoveStaticActorsFromPhysXScene() {
	PxScene* pScene = PhysXManager::GetInstance().GetScene();

	// Faire une méthode pour avoir tous les acteurs statiques
	PxU32 nbActors = pScene->getNbActors(PxActorTypeFlag::eRIGID_STATIC);
	std::vector<PxRigidActor*> actors(nbActors);
	pScene->getActors(PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), nbActors);

	for (auto& actor : actors) {
		if (actor != PlanetManager::GetInstance().GetSphere()->GetRigidStatic()		&&
			actor != PlanetManager::GetInstance().GetMountains()->GetRigidStatic()	&&
			actor != SpaceManager::GetInstance().GetStorm()->GetRigidStatic())		{
			pScene->removeActor(*actor);
		}
	}
}

void Biome::AddStaticActorsToPhysXScene() {
	std::for_each(invTriggers.begin(), invTriggers.end(), [](auto& invTrigger) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(invTrigger->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*invTrigger->GetRigidStatic());
		}
		});

	std::for_each(visTriggers.begin(), visTriggers.end(), [](auto& visTrigger) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(visTrigger->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*visTrigger->GetRigidStatic());
		}
	});

	std::for_each(colliders.begin(), colliders.end(), [](auto& collider) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(collider->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*collider->GetRigidStatic());
		}
	});
}

void Biome::Update() {
	for (auto& animal : animals) {
		animal->Update();
	}
}

void Biome::Anime(float tempsEcoule) {
}

void Biome::Draw() {
	for (auto& pCollider : colliders) {
		pCollider->GetMesh()->Draw();
	}

	for (auto& pBackSet : backSets) {
		pBackSet->GetMesh()->Draw();
	}

	for (auto& animal : animals) {
		animal->GetMesh()->Draw();
	}

	for (auto& pVisTrigger : visTriggers) {
		pVisTrigger->GetMesh()->Draw();
	}
}

void Biome::DrawShadowMap(STypeLight::Enum typeLight)
{
	for (auto& pCollider : colliders) {
		pCollider->GetMesh()->DrawShadowMap(typeLight);
	}

	for (auto& animal : animals) {
		animal->GetMesh()->DrawShadowMap(typeLight);
	}

	for (auto& pBackSet : backSets) {
		pBackSet->GetMesh()->DrawShadowMap(typeLight);
	}

	for (auto& pVisTrigger : visTriggers) {
		pVisTrigger->GetMesh()->DrawShadowMap(typeLight);
	}
}

void Biome::RemoveVisTrigger(void* userdata) {
	auto it = std::find_if(visTriggers.begin(), visTriggers.end(),
		[userdata](const auto& visTrigger) {
			return userdata == visTrigger;
		});

	if (it != visTriggers.end()) {
		visTriggers.erase(it);
	}
}


// ==================================================================================================================================================== //
// ====================================================================== CLEANUP ===================================================================== //
// ==================================================================================================================================================== //

void Biome::Cleanup() {
	for (auto& trigger : invTriggers) {
		delete trigger;
		trigger = nullptr;
	}
	invTriggers.clear();

	for (auto& trigger : visTriggers) {
		delete trigger;
		trigger = nullptr;
	}
	visTriggers.clear();

	for (auto& animal : animals) {
		delete animal;
		animal = nullptr;
	}
	animals.clear();

	for (auto& collider : colliders) {
		delete collider;
		collider = nullptr;
	}
	colliders.clear();

	for (auto& backSet : backSets) {
		delete backSet;
		backSet = nullptr;
	}
	backSets.clear();
}