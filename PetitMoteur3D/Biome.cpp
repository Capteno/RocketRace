#include "stdafx.h"
#include "Biome.h"

#include <fstream>
#include <sstream>
#include <cstdlib>  
#include <ctime> 
#include <random>

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "TextureManager.h"
#include "ChargeurOBJManager.h"
#include "MoteurWindows.h"

#include "Box.h"

float Biome::time = 0;

// ==================================================================================================================================================== //
// =============================================================== CREATION AVEC BLENDER ============================================================== //
// ==================================================================================================================================================== //

void Biome::CreateCollidersCookedBlender(ChargeurOBJ& chargeur,std::string fileName, std::string filePath, std::pair<int, int> pairLevel, STypeObject::Enum typeObject, bool isSceneQueryNeeded, bool isInBiomeA) {
	PxRigidStatic* pPhysXOBJ = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, isSceneQueryNeeded, typeObject);

	if (pPhysXOBJ != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysXOBJ); }

		std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeur);
		pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));

		colliders[new StaticMeshObject(std::move(pDirectXOBJ), pPhysXOBJ)] = pairLevel;
	}
}

void Biome::CreateCollidersPhysXBlenderWithQuat(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, std::pair<int, int> pairLevel, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom) {

	const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
	const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + addToRadius);
	const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

	PxTransform transform(positionOBJ, rotation);

	if (needRotationRandom) {	// Rotation aléatoire pour plus de réalisme selon certain cas
		float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * PxPi * 2.0f;
		const PxQuat randomRotation(randomAngle, centerToPosOBJ.getNormalized());
		transform.q = randomRotation * transform.q;
	}

	CreateCollidersPhysXBlenderWithTransform(chargeur, transform, size, pairLevel, restitution, typeObject, isInBiomeA);
}

void Biome::CreateCollidersPhysXBlenderWithTransform(ChargeurOBJ& chargeur, PxTransform transform, PxVec3 size, std::pair<int, int> pairLevel, float restitution, STypeObject::Enum typeObject, bool isInBiomeA) {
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
		pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));

		colliders[new StaticMeshObject(std::move(pMesh), pPhysX)] = pairLevel;
	}
}

void Biome::CreateBackSetBlender(ChargeurOBJ& chargeur, PxVec3 pos) {
	XMMATRIX matTranslation = XMMatrixTranslation(pos.x, pos.y, pos.z);

	std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur);
	pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET*100, RADIUS_PLANET * 100, RADIUS_PLANET * 100));
	pMesh->UpdateMatTranslation(matTranslation);

	backSets.push_back(new DirectXMeshObject(std::move(pMesh)));
}

// ==================================================================================================================================================== //
// ======================================================================= BOOSTS ===================================================================== //
// ==================================================================================================================================================== //

void Biome::InitBoosts(std::string cheminFichier) {
	std::ifstream file(cheminFichier);
	if (!file.is_open()) { return; }

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ, rotW;

		if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
			CreateVisTrigger(PxQuat(rotX, rotY, 0.0f, 1.0f), 
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBoost(),
				true, 
				STypeObject::eTriggerBoost);
		}
	}
	file.close();
}

// ==================================================================================================================================================== //
// =================================================================== MYSTERIES BOX ================================================================== //
// ==================================================================================================================================================== //

void Biome::InitMysteriesBox(std::string cheminFichier) {
	std::ifstream file(cheminFichier);
	if (!file.is_open()) { return; }

	std::vector<PxVec4> allQuatXY;

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ, rotW;
		if (lineStream >> rotX >> rotY >> rotZ >> rotW)
			allQuatXY.push_back({ rotX, rotY, rotZ, rotW });
	}
	file.close();

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(0, NB_POS_MYSTERIES_BOX);

	std::vector<int> numbers;
	for (int i = 0; i <= NB_POS_MYSTERIES_BOX; ++i) { numbers.push_back(i); }

	std::shuffle(numbers.begin(), numbers.end(), gen);
	std::vector<int> random_numbers(numbers.begin(), numbers.begin() + NB_MYSTERIES_BOX);

	for (int i = 0; i < NB_MYSTERIES_BOX; ++i) {
		int index = random_numbers[i];
		if (index < allQuatXY.size()) {
			CreateVisTrigger(
				PxQuat(allQuatXY[index].x, allQuatXY[index].y, allQuatXY[index].z, allQuatXY[index].w), 
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBoost(),
				true, 
				STypeObject::eTriggerMysterieBox);
		}
	}
}

void Biome::AddMysteriesBox(std::string cheminFichier) {
	std::ifstream file(cheminFichier);
	if (!file.is_open()) { return; }

	std::vector<PxVec4> freeQuatXY;

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ, rotW;
		if ( (lineStream >> rotX >> rotY >> rotZ >> rotW) && IsQuatFree(PxQuat(rotX, rotY, 0.0f, 1.0f))) {
			freeQuatXY.push_back({ rotX, rotY, rotZ, rotW });
		}
	}
	file.close();

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(0, freeQuatXY.size());

	std::vector<int> numbers;
	for (int i = 0; i <= freeQuatXY.size(); ++i) { numbers.push_back(i); }

	std::shuffle(numbers.begin(), numbers.end(), gen);
	std::vector<int> random_numbers(numbers.begin(), numbers.begin() + nbMysterieBoxTaken);

	for (int i = 0; i < nbMysterieBoxTaken; ++i) {
		int index = random_numbers[i];
		if (index < freeQuatXY.size()) {
			CreateVisTrigger(
				PxQuat(freeQuatXY[index].x, freeQuatXY[index].y, freeQuatXY[index].z, freeQuatXY[index].w), 
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBoost(),
				true, 
				STypeObject::eTriggerMysterieBox);
		}
	}
}

// ==================================================================================================================================================== //
// ======================================================================= PHYSX ====================================================================== //
// ==================================================================================================================================================== //

void Biome::SimulateGravity() {
	for (auto& animal : animals) {
		animal->SimulateGravity();
	}
}

void Biome::RemoveAllActorsFromPhysXScene() {
	PxScene* pScene = PhysXManager::GetInstance().GetScene();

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

	int currentLevel = SpaceManager::GetInstance().GetCurrentLevel();

	std::for_each(colliders.begin(), colliders.end(), [currentLevel](auto& collider) {
		StaticMeshObject* gameObjet = collider.first;
		std::pair<int,int> turnInfos = collider.second;
		if (PhysXManager::GetInstance().isActorInAreaVehicule(gameObjet->GetRigidStatic()) &&
			turnInfos.first  <= currentLevel &&
			turnInfos.second >= currentLevel ){
			PhysXManager::GetInstance().GetScene()->addActor(*gameObjet->GetRigidStatic());
		}
	});
}

void Biome::Update() {
	time += 0.01f;

	for (auto& animal : animals) {
		animal->Update();
	}

	for (auto& visTrigger : visTriggers) {

		// === ROTATION POUR PHYSX === //
		PxTransform currentTransform = visTrigger->GetRigidStatic()->getGlobalPose();
		PxVec3 upAxis = currentTransform.p.getNormalized();
		PxQuat rotation(ANGLE_ROTATION, upAxis);
		currentTransform.q = rotation * currentTransform.q;

		// === OSCILLATION PHYSX === //
		float displacement = AMPLITUDE_OSCI * sinf(SPEED_OSCI * time);
		PxVec3 oscillatedPosition = currentTransform.p + (upAxis * displacement);
		currentTransform.p = oscillatedPosition;

		// === MAJ TRANSFORMS === //
		visTrigger->GetRigidStatic()->setGlobalPose(currentTransform);
	}
}


// ==================================================================================================================================================== //
// ======================================================================= RENDU ====================================================================== //
// ==================================================================================================================================================== //

void Biome::Anime(float tempsEcoule) {
}

void Biome::Draw() {

	int currentLevel = SpaceManager::GetInstance().GetCurrentLevel();

	for (auto& pCollider : colliders) {
		StaticMeshObject* gameObjet = pCollider.first;
		std::pair<int, int> turnInfos = pCollider.second;

		if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
			gameObjet->GetMesh()->Draw();
		}
	}

	for (auto& pBackSet : backSets) {
		pBackSet->GetMesh()->Draw();
	}

	for (auto& animal : animals) {
		animal->GetMesh()->Draw();
	}

	for (auto& pVisTrigger : visTriggers) {

		// === ROTATION POUR DIRECTX11 === //
		PxTransform currentTransform = pVisTrigger->GetRigidStatic()->getGlobalPose();
		PxVec3 upAxis = currentTransform.p.getNormalized();
		XMFLOAT4 quaternion(-currentTransform.q.x, currentTransform.q.y, currentTransform.q.z, -currentTransform.q.w);
		XMVECTOR xmQuaternion = XMLoadFloat4(&quaternion);
		XMMATRIX rotationMatrix = XMMatrixRotationQuaternion(xmQuaternion);

		// === OSCILLATION DIRECTX11 === //
		float displacement = AMPLITUDE_OSCI * sinf(SPEED_OSCI * time);
		PxVec3 oscillatedPosition = currentTransform.p + (upAxis * displacement);
		XMMATRIX translationMatrix = XMMatrixTranslation(-oscillatedPosition.x, oscillatedPosition.y, oscillatedPosition.z);

		// === MAJ MATRICES === //
		pVisTrigger->GetMesh()->UpdateMatRotation(rotationMatrix);
		pVisTrigger->GetMesh()->UpdateMatTranslation(translationMatrix);
		pVisTrigger->GetMesh()->Draw();
	}
}

void Biome::DrawShadowMap(STypeLight::Enum typeLight) {

	int currentLevel = SpaceManager::GetInstance().GetCurrentLevel();

	for (auto& pCollider : colliders) {
		StaticMeshObject* gameObjet = pCollider.first;
		std::pair<int, int> turnInfos = pCollider.second;
		if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
			gameObjet->GetMesh()->DrawShadowMap(typeLight);
		}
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

// ==================================================================================================================================================== //
// ======================================================================= UTILS ====================================================================== //
// ==================================================================================================================================================== //

void Biome::CreateVisTrigger(PxQuat quat, ChargeurOBJ& chargeur, bool isInBiomeA, STypeObject::Enum typeObject) {

	const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
	const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + 3.0f);
	const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

	PxRigidStatic* pPhysX = PhysXManager::GetInstance().CreateBoxRigidStatic(PxTransform(positionOBJ, rotation), PxVec3(X_BOX_TRIGGER, Y_BOX_TRIGGER, Z_BOX_TRIGGER), true, typeObject); // (1.0f, 1.0f, 1.0f) sinon petit bug dans le sol

	if (pPhysX != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysX); }

		std::unique_ptr<ObjetMesh> pDirectX = std::make_unique<ObjetMesh>(chargeur);
		pDirectX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

		StaticMeshObject* pVisTrigger = new StaticMeshObject(std::move(pDirectX), pPhysX);
		pPhysX->userData = pVisTrigger;

		visTriggers.push_back(pVisTrigger);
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

bool Biome::IsQuatFree(PxQuat quat) {
	const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
	const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + 3.0f);
	const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

	auto it = std::find_if(visTriggers.begin(), visTriggers.end(), [&positionOBJ, &rotation](const auto& visTrigger) {
		return visTrigger->GetRigidStatic()->getGlobalPose().p == positionOBJ &&
			visTrigger->GetRigidStatic()->getGlobalPose().q == rotation;
		});

	return it == visTriggers.end();		// Si on trouve un élément, cela signifie qu'il n'est pas libre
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
		delete collider.first;
	}
	colliders.clear();

	for (auto& backSet : backSets) {
		delete backSet;
		backSet = nullptr;
	}
	backSets.clear();
}