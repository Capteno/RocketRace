#include "stdafx.h"
#include "Space/WarmBiome.h"

#include "GameObject/ObjectType.h"
#include "MeshObject/MeshManager.h"
#include "PhysX/PhysXManager.h"
#include "Resources/CreationWithBlender.h"
#include "Resources/OBJLoader.h"
#include "Space/Animals/Cow.h"
#include "Space/PlanetPlacement.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <climits>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// ==================================================================== OVERRIDE ====================================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::Init() {
		InitReliefs();				// Initialisation des reliefs
		InitDeathZones();			// Initialisation des zones amenant la mort du joueur (lac et lave)
		InitBuildings();			// Initialisation des batîments
		InitProps();				// Initialisation des objets "accessoires" : arbres, ballots de pailles ...
		InitAnimals();				// Initialisation des animaux
		InitTriggers();				// Initialisation des triggers
	}

	void WarmBiome::ReplaceAnimals() {
		ReplaceCows();
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATIONS GÉNÉRALES ============================================================ //
	// ==================================================================================================================================================== //

	void WarmBiome::InitReliefs() {
		InitMountains();
		InitMountainsArches();
		InitBridges();
		InitJumps();
		InitExitWall();
	}

	void WarmBiome::InitDeathZones() {
		InitLava();
		InitWaterZones();
	}

	void WarmBiome::InitBuildings() {
		InitHouses();
		InitStores();
	}

	void WarmBiome::InitProps() {
		InitTrees();
		InitBarriers();
		InitHaybales();
		InitFlags();
		//InitCones();
	}

	void WarmBiome::InitAnimals() {
		InitCows();
	}

	void WarmBiome::InitBoostsAndMysteryBoxes() {
		EraseAllBoostsAndMysteryBoxes();
		InitBoosts(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Bonus.txt"), ObjectType::SuperBoost, true);
		InitMysteryBoxes(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_MysteriesBox.txt"), true);
		takenMysteryBoxCount = 0;
	}

	void WarmBiome::InitTriggers() {
		InitTriggChangeBiome();
		InitBoostsAndMysteryBoxes();
		InitTriggGoalCow();
		InitTriggTunnel();
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES RELIEFS ============================================================ //
	// ==================================================================================================================================================== //

	void WarmBiome::InitMountains() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Montagne1.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/")), "BiomeChaud_Montagne1.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Montagne2.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/")), "BiomeChaud_Montagne2.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Montagne3.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/")), "BiomeChaud_Montagne3.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));

		auto gameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Montagne4.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/")), "BiomeChaud_Montagne4.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject4), std::pair<int, int>(1, INT_MAX));

		auto gameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Montagne5.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/")), "BiomeChaud_Montagne5.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject5), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitMountainsArches() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Arche1.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/")), "BiomeChaud_Arche1.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Arche2.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/")), "BiomeChaud_Arche2.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitBridges() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Pont1.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/")), "BiomeChaud_Pont1.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Pont2.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/")), "BiomeChaud_Pont2.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitJumps() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Saut1.obj", DataPath("Models/BiomeChaud/Reliefs/Jumps/")), "BiomeChaud_Saut1.obj", DataPath("Models/BiomeChaud/Reliefs/Jumps/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitExitWall() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_ExitWall.obj", DataPath("Models/BiomeChaud/Reliefs/")), "BiomeChaud_ExitWall.obj", DataPath("Models/BiomeChaud/Reliefs/"), 0.3f, ObjectType::HardObject, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::InitLava() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Lave.obj", DataPath("Models/BiomeChaud/DeathZones/Lave/")), "BiomeChaud_Lave.obj", DataPath("Models/BiomeChaud/DeathZones/Lave/"), 4.3f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(3, INT_MAX));
	}

	void WarmBiome::InitWaterZones() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Lac1.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/")), "BiomeChaud_Lac1.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/"), 0.0f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Lac2.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/")), "BiomeChaud_Lac2.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/"), 0.0f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Riviere1-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/")), "BiomeChaud_Riviere1-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 0.3f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));

		auto gameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Riviere1-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/")), "BiomeChaud_Riviere1-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 0.3f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject4), std::pair<int, int>(1, INT_MAX));

		auto gameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Riviere2-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/")), "BiomeChaud_Riviere2-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 1.5f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject5), std::pair<int, int>(1, INT_MAX));

		auto gameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Riviere2-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/")), "BiomeChaud_Riviere2-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 1.5f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject6), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::InitHouses() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/Biomechaud_Maison.txt"))) {
			CreateHouse(quat);
		}
	}

	void WarmBiome::InitStores() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/Biomechaud_Store.txt"))) {
			CreateStore(quat);
		}
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATION DES PROPS ============================================================= //
	// ==================================================================================================================================================== //

	void WarmBiome::InitTrees() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Arbre.txt"))) {
			CreateTree(quat, std::pair<int, int>(1, INT_MAX));
		}

		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_ArbreTemp.txt"))) {
			CreateTree(quat, std::pair<int, int>(1, 1));
		}
	}

	void WarmBiome::InitBarriers() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Barriere.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					MeshManager::GetInstance().Get("BiomeChaud_Barriere.obj", DataPath("Models/BiomeChaud/Props/")),
					PxVec3(0.75f, 4.0f, 10.0f),
					quat,
					0.5f,
					+2.0f,
					ObjectType::HardObject,
					true,
					false
				);

			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}


		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Barriere1.obj", DataPath("Models/BiomeChaud/Reliefs/")), "BiomeChaud_Barriere1.obj", DataPath("Models/BiomeChaud/Reliefs/"), 2.0f, ObjectType::HardObject, false, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, 1));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Barriere2.obj", DataPath("Models/BiomeChaud/Reliefs/")), "BiomeChaud_Barriere2.obj", DataPath("Models/BiomeChaud/Reliefs/"), 2.0f, ObjectType::HardObject, false, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, 1));
	}

	void WarmBiome::InitHaybales() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Ballot.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					MeshManager::GetInstance().Get("BiomeChaud_Ballot.obj", DataPath("Models/BiomeChaud/Props/")),
					PxVec3(2.0f, 2.0f, 3.85f),
					quat,
					0.5f,
					1.5f,
					ObjectType::HayBale,
					true,
					true
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void WarmBiome::InitFlags() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_DrapeauFrance1.obj", DataPath("Models/BiomeChaud/Props/")), "BiomeChaud_DrapeauFrance1.obj", DataPath("Models/BiomeChaud/Props/"), 0.3f, ObjectType::HardObject, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_DrapeauFrance2.obj", DataPath("Models/BiomeChaud/Props/")), "BiomeChaud_DrapeauFrance2.obj", DataPath("Models/BiomeChaud/Props/"), 0.3f, ObjectType::HardObject, true, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitCones() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeChaud_Plots.obj", DataPath("Models/BiomeChaud/Props/")), "BiomeChaud_Plots.obj", DataPath("Models/BiomeChaud/Props/"), 0.2f, ObjectType::HardObject, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, 3));
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
	// ==================================================================================================================================================== //

	void WarmBiome::InitCows() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Cow.txt"))) {
			CreateCow(quat);
		}
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES TRIGGERS =========================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::InitTriggChangeBiome() {
		AddTrigger(TRANSFORM_TRIGGER_AB, ObjectType::ChangingBiome);
	}

	void WarmBiome::InitTriggGoalCow() {
		AddTrigger(TRANSFORM_TRIGGER_GOAL_COW, ObjectType::GoalCow);
	}

	void WarmBiome::InitTriggTunnel() {
		AddTrigger(TRANSFORM_TRIGGER_TUNNEL_WARM_AB, ObjectType::EntryTunnel);
		AddTrigger(TRANSFORM_TRIGGER_TUNNEL_WARM_BA, ObjectType::ExitTunnel);
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CREATION ===================================================================== //
	// ==================================================================================================================================================== //

	// ============================= MAISON ============================= //

	void WarmBiome::CreateHouse(PxQuat quat) {
		const int randomCount = std::rand() % 2;
		const PxVec3 size;
		OBJLoader loader;

		if (randomCount == 0)	{ CreateHouse1(quat); }
		else				{ CreateHouse2(quat); }
	}

	void WarmBiome::CreateHouse1(PxQuat quat) {
		auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				MeshManager::GetInstance().Get("BiomeChaud_Maison.obj", DataPath("Models/BiomeChaud/Buildings/")),
				HITBOX_SIZE_HOUSE_1,
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				DIFF_RADIUS_HOUSE_1,
				ObjectType::HardObject,
				true,
				true
			);
		colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::CreateHouse2(PxQuat quat) {
		auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				MeshManager::GetInstance().Get("BiomeChaud_Maison2.obj", DataPath("Models/BiomeChaud/Buildings/")),
				HITBOX_SIZE_HOUSE_2,
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				DIFF_RADIUS_HOUSE_2,
				ObjectType::HardObject,
				true,
				true
			);
		colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
	}

	// ============================= STORE ============================= //

	void WarmBiome::CreateStore(PxQuat quat) {
		auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				MeshManager::GetInstance().Get("BiomeChaud_Store.obj", DataPath("Models/BiomeChaud/Buildings/")),
				PxVec3(9.0f, 4.0f, 7.0f),
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				-0.7f,
				ObjectType::HardObject,
				true,
				true
			);
		colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
	}

	// ============================= ARBRE ============================= //

	void WarmBiome::CreateTree(PxQuat quat, std::pair <int, int> pair) {
		const int randomCount = std::rand() % 2;
		const Mesh& mesh = MeshManager::GetInstance().Get(randomCount == 0 ? "BiomeChaud_Arbre1.obj" : "BiomeChaud_Arbre2.obj", DataPath("Models/BiomeChaud/Arbres/"));

		auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				mesh,
				PxVec3(1.1f, 4.0f, 1.1f),
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				-1.0f,
				ObjectType::HardObject,
				true,
				true
			);
		colliders.emplace_back(std::move(gameObject), pair);
	}

	// ============================= VACHE ============================= //

	void WarmBiome::CreateCow(PxQuat quat) {
		animals.push_back(std::make_unique<Cow>(SurfaceTransform(quat, DIFF_RADIUS_COW), true));
	}

	// ==================================================================================================================================================== //
	// =================================================================== REPLACEMENT ==================================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::ReplaceCows() {
		const std::vector<PxQuat> quats = ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Cow.txt"));
		for (size_t idx = 0; idx < quats.size(); ++idx) {
			ResetAnimal(*animals[idx], SurfaceTransform(quats[idx], DIFF_RADIUS_COW));
		}
	}

	void WarmBiome::ReplaceBonusMalus() {
		EraseAllBoosts();
		InitBoosts(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Bonus.txt"), ObjectType::SuperBoost, true);

		AddMysteryBoxes(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_MysteriesBox.txt"), true);
		takenMysteryBoxCount = 0;
	}
} // namespace RocketRace
