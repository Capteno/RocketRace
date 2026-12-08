#include "stdafx.h"
#include "Space/Biome.h"

#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightId.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Resources/OBJLoader.h"
#include "Resources/OBJLoaderManager.h"
#include "Space/PlanetManager.h"
#include "Space/SpaceManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	float Biome::time = 0;

	void Biome::EraseAllBoostsMysteries() {
		EraseAllMysteries();
		EraseAllBoosts();
	}

	// ==================================================================================================================================================== //
	// ======================================================================= BOOSTS ===================================================================== //
	// ==================================================================================================================================================== //

	void Biome::InitBoosts(std::string filePath, ObjectType objectType, bool isInBiomeA) {
		std::ifstream file(filePath);
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;

			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				CreateVisTrigger(PxQuat(rotX, rotY, rotZ, 1.0f),
					*OBJLoaderManager::GetInstance().GetOBJLoaderBoost(),
					isInBiomeA,
					objectType);
			}
		}
		file.close();
	}

	void Biome::EraseAllBoosts() {
		std::erase_if(visTriggers, [](const std::unique_ptr<GameObject>& visTrigger) {
			PxShape* pShape = nullptr;
			visTrigger.get()->GetActor()->getShapes(&pShape, 1);
			if (!pShape) return false;
			const PxU32 word0 = pShape->getSimulationFilterData().word0;
			return word0 == ToIndex(ObjectType::Boost) || word0 == ToIndex(ObjectType::SuperBoost) || word0 == ToIndex(ObjectType::SuperSuperBoost);
		});
	}

	// ==================================================================================================================================================== //
	// =================================================================== MYSTERIES BOX ================================================================== //
	// ==================================================================================================================================================== //

	void Biome::InitMysteriesBox(std::string filePath, bool isInBiomeA) {
		std::ifstream file(filePath);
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
		std::vector<size_t> numbers;
		for (size_t i = 0; i <= NB_POS_MYSTERIES_BOX; ++i) { numbers.push_back(i); }

		std::shuffle(numbers.begin(), numbers.end(), gen);
		std::vector<size_t> random_numbers(numbers.begin(), numbers.begin() + NB_MYSTERIES_BOX);

		for (size_t i = 0; i < NB_MYSTERIES_BOX; ++i) {
			const size_t index = random_numbers[i];
			if (index < allQuatXY.size()) {
				CreateVisTrigger(
					PxQuat(allQuatXY[index].x, allQuatXY[index].y, allQuatXY[index].z, allQuatXY[index].w), 
					*OBJLoaderManager::GetInstance().GetOBJLoaderMalus(),
					isInBiomeA,
					ObjectType::MysterieBox);
			}
		}
	}

	void Biome::AddMysteriesBox(std::string filePath, bool isInBiomeA) {
		std::ifstream file(filePath);
		if (!file.is_open()) { return; }

		std::vector<PxVec4> freeQuatXY;

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if ( (lineStream >> rotX >> rotY >> rotZ >> rotW) && IsQuatFree(PxQuat(rotX, rotY, rotZ, 1.0f))) {
				freeQuatXY.push_back({ rotX, rotY, rotZ, rotW });
			}
		}
		file.close();

		std::random_device rd;
		std::mt19937 gen(rd());
		std::vector<size_t> numbers;
		for (size_t i = 0; i <= freeQuatXY.size(); ++i) { numbers.push_back(i); }

		std::shuffle(numbers.begin(), numbers.end(), gen);
		std::vector<size_t> random_numbers(numbers.begin(), numbers.begin() + nbMysterieBoxTaken);

		for (unsigned int i = 0; i < nbMysterieBoxTaken; ++i) {
			const size_t index = random_numbers[i];
			if (index < freeQuatXY.size()) {
				CreateVisTrigger(
					PxQuat(freeQuatXY[index].x, freeQuatXY[index].y, freeQuatXY[index].z, freeQuatXY[index].w), 
					*OBJLoaderManager::GetInstance().GetOBJLoaderMalus(),
					isInBiomeA,
					ObjectType::MysterieBox);
			}
		}
	}

	void Biome::EraseAllMysteries() {
		std::erase_if(visTriggers, [](const std::unique_ptr<GameObject>& visTrigger) {
			PxShape* pShape = nullptr;
			visTrigger.get()->GetActor()->getShapes(&pShape, 1);
			return pShape && pShape->getSimulationFilterData().word0 == ToIndex(ObjectType::MysterieBox);
		});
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
				actor != PlanetManager::GetInstance().GetSphere()->GetActor()		&&		
				actor != SpaceManager::GetInstance().GetStorm()->GetActor()		&&
				actor != PlanetManager::GetInstance().GetEquator()->GetActor())		{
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

			if (actor != PlanetManager::GetInstance().GetSphere()->GetActor()		&&
				actor != SpaceManager::GetInstance().GetStorm()->GetActor()		&&
				actor != PlanetManager::GetInstance().GetEquator()->GetActor()	){
				pScene->removeActor(*actor);
			}
		}
	}

	void Biome::AddStaticActorsToPhysXScene() {
		std::for_each(invTriggers.begin(), invTriggers.end(), [](PhysicsBody& invTrigger) {
			if (PhysXManager::GetInstance().IsActorInAreaVehicle(invTrigger.Actor())) {
				PhysXManager::GetInstance().GetScene()->addActor(*invTrigger.Actor());
			}
			});

		std::for_each(visTriggers.begin(), visTriggers.end(), [](std::unique_ptr<GameObject>& visTrigger) {
			if (PhysXManager::GetInstance().IsActorInAreaVehicle(visTrigger.get()->GetActor())) {
				PhysXManager::GetInstance().GetScene()->addActor(*visTrigger.get()->GetActor());
			}
		});

		const int currentLevel = VehicleManager::GetInstance().GetVehicle()->GetLevel();

		std::for_each(colliders.begin(), colliders.end(), [currentLevel](auto& collider) {
			GameObject* gameObject = collider.first.get();
			std::pair<int,int> turnInfos = collider.second;
			if (PhysXManager::GetInstance().IsActorInAreaVehicle(gameObject->GetActor()) &&
				turnInfos.first  <= currentLevel &&
				turnInfos.second >= currentLevel ){
				PhysXManager::GetInstance().GetScene()->addActor(*gameObject->GetActor());
			}
		});

		const auto& pMountains = PlanetManager::GetInstance().GetMountains();
		std::for_each(pMountains.begin(), pMountains.end(), [](auto& mountain) {
			if (PhysXManager::GetInstance().IsActorInAreaVehicle(mountain->GetActor())) {
				PhysXManager::GetInstance().GetScene()->addActor(*mountain->GetActor());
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
			PxTransform currentTransform = visTrigger->GetActor()->getGlobalPose();
			PxVec3 upAxis = currentTransform.p.getNormalized();
			PxQuat rotation(ANGLE_ROTATION, upAxis);
			currentTransform.q = rotation * currentTransform.q;

			// === OSCILLATION PHYSX === //
			float displacement = AMPLITUDE_OSCI * sinf(SPEED_OSCI * time);
			PxVec3 oscillatedPosition = currentTransform.p + (upAxis * displacement);
			currentTransform.p = oscillatedPosition;

			// === MAJ TRANSFORMS === //
			visTrigger->GetActor()->setGlobalPose(currentTransform);
		}
	}

	// ==================================================================================================================================================== //
	// ======================================================================= RENDU ====================================================================== //
	// ==================================================================================================================================================== //

	void Biome::Draw() {

		const unsigned int currentLevel = VehicleManager::GetInstance().GetVehicle()->GetLevel();

		for (auto& pCollider : colliders) {
			GameObject* gameObject = pCollider.first.get();
			std::pair<unsigned int, unsigned int> turnInfos = pCollider.second;

			if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
				gameObject->GetMesh()->Draw();
			}
		}

		for (auto& pBackSet : backSets) {
			pBackSet->Draw();
		}

		for (auto& animal : animals) {
			animal->GetMesh()->Draw();
		}

		for (auto& pVisTrigger : visTriggers) {

			// === ROTATION POUR DIRECTX11 === //
			PxTransform currentTransform = pVisTrigger->GetActor()->getGlobalPose();
			PxVec3 upAxis = currentTransform.p.getNormalized();
			XMFLOAT4 quaternion(-currentTransform.q.x, currentTransform.q.y, currentTransform.q.z, -currentTransform.q.w);
			XMVECTOR xmQuaternion = XMLoadFloat4(&quaternion);
			XMMATRIX rotationMatrix = XMMatrixRotationQuaternion(xmQuaternion);

			// === OSCILLATION DIRECTX11 === //
			float displacement = AMPLITUDE_OSCI * sinf(SPEED_OSCI * time);
			PxVec3 oscillatedPosition = currentTransform.p + (upAxis * displacement);
			XMMATRIX translationMatrix = XMMatrixTranslation(-oscillatedPosition.x, oscillatedPosition.y, oscillatedPosition.z);

			// === MAJ MATRICES === //
			pVisTrigger->GetMesh()->UpdateMatRotationTranslation(rotationMatrix, translationMatrix);
			pVisTrigger->GetMesh()->Draw();
		}
	}

	void Biome::DrawShadowMap(LightId lightId) {

		const int currentLevel = VehicleManager::GetInstance().GetVehicle()->GetLevel();

		for (auto& pCollider : colliders) {
			GameObject* gameObject = pCollider.first.get();
			std::pair<int, int> turnInfos = pCollider.second;
			if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
				gameObject->GetMesh()->DrawShadowMap(lightId);
			}
		}

		for (auto& animal : animals) {
			animal->GetMesh()->DrawShadowMap(lightId);
		}

		for (auto& pBackSet : backSets) {
			pBackSet->DrawShadowMap(lightId);
		}

		for (auto& pVisTrigger : visTriggers) {
			pVisTrigger->GetMesh()->DrawShadowMap(lightId);
		}
	}

	// ==================================================================================================================================================== //
	// ======================================================================= UTILS ====================================================================== //
	// ==================================================================================================================================================== //

	void Biome::CreateVisTrigger(PxQuat quat, OBJLoader& loader, bool isInBiomeA, ObjectType objectType) {

		const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		float diffPos = 0.0f;
		if (objectType==ObjectType::SuperSuperBoost) {
			diffPos = 15.0f;
		}
		const PxVec3 positionOBJ = (centerToPosOBJ ) * (RADIUS_PLANET + 3.2f + diffPos);
		const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

		PhysicsBody physicsBody= PhysXManager::GetInstance().CreateBoxRigidStatic(PxTransform(positionOBJ, rotation), PxVec3(X_BOX_TRIGGER, Y_BOX_TRIGGER, Z_BOX_TRIGGER), true, objectType);

		if (physicsBody.Actor()) {
			if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor()); }

			std::unique_ptr<MeshObject> pDirectX = std::make_unique<MeshObject>(loader);
			pDirectX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

			auto pVisTrigger = std::make_unique<GameObject>(std::move(pDirectX), std::move(physicsBody));
			pVisTrigger.get()->GetActor()->userData = pVisTrigger.get();

			visTriggers.push_back(std::move(pVisTrigger));
		}
	}

	void Biome::RemoveVisTrigger(void* userdata) {
		auto it = std::find_if(visTriggers.begin(), visTriggers.end(),
			[userdata](const auto& visTrigger) {
				return userdata == visTrigger.get();
			});

		if (it != visTriggers.end()) {
			visTriggersToDelete.push_back(std::move(*it));
			visTriggers.erase(it);
		}
	}

	bool Biome::IsQuatFree(PxQuat quat) {
		const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + 3.0f);
		const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

		auto it = std::find_if(visTriggers.begin(), visTriggers.end(), [&positionOBJ, &rotation](const auto& visTrigger) {
			return visTrigger->GetActor()->getGlobalPose().p == positionOBJ /* &&
				visTrigger->GetActor()->getGlobalPose().q == rotation*/;
			});

		return it == visTriggers.end();		// Si on trouve un élément, cela signifie qu'il n'est pas libre
	}
} // namespace RocketRace
