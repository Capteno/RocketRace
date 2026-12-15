#include "stdafx.h"
#include "Space/Biome.h"

#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightId.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Render/MeshManager.h"
#include "Space/PlanetManager.h"
#include "Space/PlanetPlacement.h"
#include "Space/SpaceManager.h"
#include "Utils/Constants.h"
#include "Utils/Random.h"

#include <PxPhysicsAPI.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	float Biome::time = 0;

	// ==================================================================================================================================================== //
	// ============================================================== LECTURE DES PLACEMENTS ============================================================== //
	// ==================================================================================================================================================== //

	std::vector<PxQuat> ReadPlacements(const std::string& path) {
		std::vector<PxQuat> quats;
		std::ifstream file(path);
		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			PxQuat quat;
			lineStream >> quat.x >> quat.y >> quat.z >> quat.w;
			if (lineStream) { quats.push_back(quat); }	// ligne incomplète ou vide : ignorée
		}
		return quats;
	}

	// ==================================================================================================================================================== //
	// =================================================================== MISE À JOUR ==================================================================== //
	// ==================================================================================================================================================== //

	void Biome::SimulateGravity() {
		for (auto& animal : animals) {
			animal->SimulateGravity();
		}
	}

	void Biome::Update() {
		time += 0.01f;

		for (auto& animal : animals) {
			animal->Update();
		}

		for (auto& visTrigger : visTriggers) {
			// ===== Rotation PhysX =====
			PxTransform currentTransform = visTrigger->GetActor()->getGlobalPose();
			PxVec3 upAxis = currentTransform.p.getNormalized();
			PxQuat rotation(ANGLE_ROTATION, upAxis);
			currentTransform.q = rotation * currentTransform.q;

			// ===== Oscillation PhysX =====
			float displacement = AMPLITUDE_OSCI * (sinf(SPEED_OSCI * time) - sinf(SPEED_OSCI * (time-0.01f)));
			PxVec3 oscillatedPosition = currentTransform.p + (upAxis * displacement);
			currentTransform.p = oscillatedPosition;

			// ===== Mise à jour de la pose =====
			visTrigger->GetActor()->setGlobalPose(currentTransform);
		}
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RENDU ======================================================================= //
	// ==================================================================================================================================================== //

	void Biome::Draw() {
		const unsigned int currentLevel = VehicleManager::GetInstance().GetVehicle()->GetLevel();

		for (auto& collider : colliders) {
			GameObject* gameObject = collider.first.get();
			std::pair<unsigned int, unsigned int> turnInfos = collider.second;

			if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
				gameObject->GetDrawable()->Draw();
			}
		}

		for (auto& backdrop : backdrops) {
			backdrop->Draw();
		}

		for (auto& animal : animals) {
			animal->GetDrawable()->Draw();
		}

		for (auto& visTrigger : visTriggers) {
			// ===== Rotation DirectX 11 =====
			PxTransform currentTransform = visTrigger->GetActor()->getGlobalPose();
			XMFLOAT4 quaternion(-currentTransform.q.x, currentTransform.q.y, currentTransform.q.z, -currentTransform.q.w);
			XMVECTOR xmQuaternion = XMLoadFloat4(&quaternion);
			XMMATRIX rotationMatrix = XMMatrixRotationQuaternion(xmQuaternion);

			// ===== Translation DirectX 11 =====
			const XMMATRIX translationMatrix = XMMatrixTranslation(-currentTransform.p.x, currentTransform.p.y, currentTransform.p.z);

			// ===== Mise à jour des matrices =====
			visTrigger->GetDrawable()->UpdateMatRotationTranslation(rotationMatrix, translationMatrix);
			visTrigger->GetDrawable()->Draw();
		}
	}

	void Biome::DrawShadowMap(LightId lightId) {
		const int currentLevel = VehicleManager::GetInstance().GetVehicle()->GetLevel();

		for (auto& collider : colliders) {
			GameObject* gameObject = collider.first.get();
			std::pair<int, int> turnInfos = collider.second;
			if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
				gameObject->GetDrawable()->DrawShadowMap(lightId);
			}
		}

		for (auto& animal : animals) {
			animal->GetDrawable()->DrawShadowMap(lightId);
		}

		for (auto& backdrop : backdrops) {
			backdrop->DrawShadowMap(lightId);
		}

		for (auto& visTrigger : visTriggers) {
			visTrigger->GetDrawable()->DrawShadowMap(lightId);
		}
	}

	// ==================================================================================================================================================== //
	// ============================================================= BOOSTS ET BOÎTES MYSTÈRE ============================================================= //
	// ==================================================================================================================================================== //

	void Biome::EraseAllBoostsAndMysteryBoxes() {
		EraseAllMysteryBoxes();
		EraseAllBoosts();
	}

	void Biome::InitBoosts(std::string filePath, ObjectType objectType, bool isActiveAtStart) {
		for (const PxQuat& quat : ReadPlacements(filePath)) {
			CreateVisTrigger(quat,
				MeshManager::GetInstance().Get("bolt.obj", DataPath("Models/Global/Utils/")),
				isActiveAtStart,
				objectType);
		}
	}

	void Biome::EraseAllBoosts() {
		std::erase_if(visTriggers, [](const std::unique_ptr<GameObject>& visTrigger) {
			PxShape* shape = nullptr;
			visTrigger.get()->GetActor()->getShapes(&shape, 1);
			if (!shape) {
				return false;
			}

			const PxU32 word0 = shape->getSimulationFilterData().word0;
			return word0 == ToIndex(ObjectType::Boost) || word0 == ToIndex(ObjectType::SuperBoost) || word0 == ToIndex(ObjectType::SuperSuperBoost);
		});
	}

	void Biome::InitMysteryBoxes(std::string filePath, bool isActiveAtStart) {
		const std::vector<PxQuat> allQuats = ReadPlacements(filePath);

		std::vector<size_t> numbers;
		for (size_t i = 0; i <= NB_POS_MYSTERIES_BOX; ++i) { numbers.push_back(i); }

		std::shuffle(numbers.begin(), numbers.end(), Random::Engine());
		std::vector<size_t> randomNumbers(numbers.begin(), numbers.begin() + NB_MYSTERIES_BOX);

		for (size_t i = 0; i < NB_MYSTERIES_BOX; ++i) {
			const size_t index = randomNumbers[i];
			if (index < allQuats.size()) {
				CreateVisTrigger(
					allQuats[index],
					MeshManager::GetInstance().Get("malus.obj", DataPath("Models/Global/Utils/")),
					isActiveAtStart,
					ObjectType::MysteryBox);
			}
		}
	}

	void Biome::AddMysteryBoxes(std::string filePath, bool isActiveAtStart) {
		std::vector<PxQuat> freeQuats = ReadPlacements(filePath);
		std::erase_if(freeQuats, [this](const PxQuat& quat) { return !IsQuatFree(quat); });

		std::vector<size_t> numbers;
		for (size_t i = 0; i <= freeQuats.size(); ++i) { numbers.push_back(i); }

		std::shuffle(numbers.begin(), numbers.end(), Random::Engine());
		std::vector<size_t> randomNumbers(numbers.begin(), numbers.begin() + takenMysteryBoxCount);

		for (unsigned int i = 0; i < takenMysteryBoxCount; ++i) {
			const size_t index = randomNumbers[i];
			if (index < freeQuats.size()) {
				CreateVisTrigger(
					freeQuats[index],
					MeshManager::GetInstance().Get("malus.obj", DataPath("Models/Global/Utils/")),
					isActiveAtStart,
					ObjectType::MysteryBox);
			}
		}
	}

	void Biome::EraseAllMysteryBoxes() {
		std::erase_if(visTriggers, [](const std::unique_ptr<GameObject>& visTrigger) {
			PxShape* shape = nullptr;
			visTrigger.get()->GetActor()->getShapes(&shape, 1);
			return shape && shape->getSimulationFilterData().word0 == ToIndex(ObjectType::MysteryBox);
		});
	}

	// ==================================================================================================================================================== //
	// ================================================================ TRIGGERS VISIBLES ================================================================= //
	// ==================================================================================================================================================== //

	void Biome::CreateVisTrigger(PxQuat quat, const Mesh& mesh, bool isActiveAtStart, ObjectType objectType) {
		float diffPos = 0.0f;
		if (objectType == ObjectType::SuperSuperBoost) {
			diffPos = 15.0f;
		}

		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateBoxRigidStatic(SurfaceTransform(quat, 3.2f + diffPos), PxVec3(X_BOX_TRIGGER, Y_BOX_TRIGGER, Z_BOX_TRIGGER), true, objectType);

		if (physicsBody.Actor()) {
			if (isActiveAtStart) { PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor()); }

			std::unique_ptr<MeshObject> directX = std::make_unique<MeshObject>(mesh);
			directX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

			auto visTrigger = std::make_unique<GameObject>(std::move(directX), std::move(physicsBody));
			visTrigger.get()->GetActor()->userData = visTrigger.get();

			visTriggers.push_back(std::move(visTrigger));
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
		const PxVec3 dir = SurfaceDirection(quat);
		return std::none_of(visTriggers.begin(), visTriggers.end(), [&dir](const auto& visTrigger) {
			return visTrigger->GetActor()->getGlobalPose().p.getNormalized().dot(dir) > 0.9999f; // même direction depuis le centre
			});
	}

	// ==================================================================================================================================================== //
	// =================================================================== SCÈNE PHYSX ==================================================================== //
	// ==================================================================================================================================================== //

	void Biome::RemoveAllActorsFromPhysXScene() {
		PxScene* scene = PhysXManager::GetInstance().GetScene();

		PxU32 actorCount = scene->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC);
		std::vector<PxRigidActor*> actors(actorCount);
		scene->getActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), actorCount);

		for (auto& actor : actors) {
			if (actor != VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()	&&
				actor != PlanetManager::GetInstance().GetSphere()->GetActor()		&&
				actor != SpaceManager::GetInstance().GetStorm()->GetActor()		&&
				actor != PlanetManager::GetInstance().GetEquator()->GetActor())		{
				scene->removeActor(*actor);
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
		PxScene* scene = PhysXManager::GetInstance().GetScene();

		PxU32 actorCount = scene->getNbActors(PxActorTypeFlag::eRIGID_STATIC);
		std::vector<PxRigidActor*> actors(actorCount);
		scene->getActors(PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), actorCount);

		for (auto& actor : actors) {
			if (actor != PlanetManager::GetInstance().GetSphere()->GetActor()		&&
				actor != SpaceManager::GetInstance().GetStorm()->GetActor()		&&
				actor != PlanetManager::GetInstance().GetEquator()->GetActor()	){
				scene->removeActor(*actor);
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

		const auto& mountains = PlanetManager::GetInstance().GetMountains();
		std::for_each(mountains.begin(), mountains.end(), [](auto& mountain) {
			if (PhysXManager::GetInstance().IsActorInAreaVehicle(mountain->GetActor())) {
				PhysXManager::GetInstance().GetScene()->addActor(*mountain->GetActor());
			}
		});
	}

	// ==================================================================================================================================================== //
	// =============================================================== UTILITAIRES PROTÉGÉS =============================================================== //
	// ==================================================================================================================================================== //

	void Biome::AddTrigger(const PxTransform& transform, ObjectType objectType) {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateBoxRigidStatic(transform, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, objectType);

		if (physicsBody.Actor()) {
			PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor());
			invTriggers.push_back(std::move(physicsBody));
		}
	}

	void Biome::ResetAnimal(GameObject& animal, const PxTransform& transform) {
		PxRigidDynamic* actor = animal.GetRigidDynamic();
		actor->setGlobalPose(transform);
		actor->setLinearVelocity(PxVec3(0.0f, 0.0f, 0.0f));
		actor->setAngularVelocity(PxVec3(0.0f, 0.0f, 0.0f));
	}
} // namespace RocketRace
