#include "stdafx.h"
#include "Space/WarmBiome.h"

#include "GameObject/ObjectType.h"
#include "PhysX/PhysXManager.h"
#include "Resources/CreationWithBlender.h"
#include "Resources/OBJLoader.h"
#include "Resources/OBJLoaderManager.h"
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
		OBJLoader loaderMountain1;
		OBJLoader loaderMountain2;
		OBJLoader loaderMountain3;
		OBJLoader loaderMountain4;
		OBJLoader loaderMountain5;

		loaderMountain1.Load(LoadParams{ "BiomeChaud_Montagne1.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain1, "BiomeChaud_Montagne1.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		loaderMountain2.Load(LoadParams{ "BiomeChaud_Montagne2.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain2, "BiomeChaud_Montagne2.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		loaderMountain3.Load(LoadParams{ "BiomeChaud_Montagne3.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain3, "BiomeChaud_Montagne3.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));

		loaderMountain4.Load(LoadParams{ "BiomeChaud_Montagne4.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto gameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain4, "BiomeChaud_Montagne4.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject4), std::pair<int, int>(1, INT_MAX));

		loaderMountain5.Load(LoadParams{ "BiomeChaud_Montagne5.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto gameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain5, "BiomeChaud_Montagne5.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject5), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitMountainsArches() {
		OBJLoader loaderArch1;
		OBJLoader loaderArch2;

		loaderArch1.Load(LoadParams{ "BiomeChaud_Arche1.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderArch1, "BiomeChaud_Arche1.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		loaderArch2.Load(LoadParams{ "BiomeChaud_Arche2.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderArch2, "BiomeChaud_Arche2.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitBridges() {
		OBJLoader loaderBridge1;
		OBJLoader loaderBridge2;

		loaderBridge1.Load(LoadParams{ "BiomeChaud_Pont1.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderBridge1, "BiomeChaud_Pont1.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		loaderBridge2.Load(LoadParams{ "BiomeChaud_Pont2.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderBridge2, "BiomeChaud_Pont2.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitJumps() {
		OBJLoader loaderJump1;

		loaderJump1.Load(LoadParams{ "BiomeChaud_Saut1.obj", DataPath("Models/BiomeChaud/Reliefs/Jumps/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderJump1, "BiomeChaud_Saut1.obj", DataPath("Models/BiomeChaud/Reliefs/Jumps/"), 0.3f, ObjectType::Relief, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitExitWall() {
		OBJLoader loaderExitWall;
		loaderExitWall.Load(LoadParams{ "BiomeChaud_ExitWall.obj", DataPath("Models/BiomeChaud/Reliefs/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderExitWall, "BiomeChaud_ExitWall.obj", DataPath("Models/BiomeChaud/Reliefs/"), 0.3f, ObjectType::HardObject, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::InitLava() {
		OBJLoader loaderLava;
		loaderLava.Load(LoadParams{ "BiomeChaud_Lave.obj", DataPath("Models/BiomeChaud/DeathZones/Lave/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderLava, "BiomeChaud_Lave.obj", DataPath("Models/BiomeChaud/DeathZones/Lave/"), 4.3f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(3, INT_MAX));
	}

	void WarmBiome::InitWaterZones() {
		OBJLoader loaderLake1;
		OBJLoader loaderLake2;
		OBJLoader loaderRiver11;
		OBJLoader loaderRiver12;
		OBJLoader loaderRiver21;
		OBJLoader loaderRiver22;

		loaderLake1.Load(LoadParams{ "BiomeChaud_Lac1.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderLake1, "BiomeChaud_Lac1.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/"), 0.0f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		loaderLake2.Load(LoadParams{ "BiomeChaud_Lac2.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderLake2, "BiomeChaud_Lac2.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/"), 0.0f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		loaderRiver11.Load(LoadParams{ "BiomeChaud_Riviere1-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/") });
		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRiver11, "BiomeChaud_Riviere1-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 0.3f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));

		loaderRiver12.Load(LoadParams{ "BiomeChaud_Riviere1-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/") });
		auto gameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRiver12, "BiomeChaud_Riviere1-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 0.3f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject4), std::pair<int, int>(1, INT_MAX));

		loaderRiver21.Load(LoadParams{ "BiomeChaud_Riviere2-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/") });
		auto gameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRiver21, "BiomeChaud_Riviere2-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 1.5f, ObjectType::DeadZone, false, true);
		colliders.emplace_back(std::move(gameObject5), std::pair<int, int>(1, INT_MAX));

		loaderRiver22.Load(LoadParams{ "BiomeChaud_Riviere2-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/") });
		auto gameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRiver22, "BiomeChaud_Riviere2-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 1.5f, ObjectType::DeadZone, false, true);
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
					*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmBarrier(),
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

		OBJLoader loaderBarrier1;
		OBJLoader loaderBarrier2;

		loaderBarrier1.Load(LoadParams{ "BiomeChaud_Barriere1.obj", DataPath("Models/BiomeChaud/Reliefs/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderBarrier1, "BiomeChaud_Barriere1.obj", DataPath("Models/BiomeChaud/Reliefs/"), 2.0f, ObjectType::HardObject, false, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, 1));

		loaderBarrier2.Load(LoadParams{ "BiomeChaud_Barriere2.obj", DataPath("Models/BiomeChaud/Reliefs/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderBarrier2, "BiomeChaud_Barriere2.obj", DataPath("Models/BiomeChaud/Reliefs/"), 2.0f, ObjectType::HardObject, false, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, 1));
	}

	void WarmBiome::InitHaybales() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Ballot.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmBale(),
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
		OBJLoader loaderFlagFrance1;
		loaderFlagFrance1.Load(LoadParams{ "BiomeChaud_DrapeauFrance1.obj", DataPath("Models/BiomeChaud/Props/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderFlagFrance1, "BiomeChaud_DrapeauFrance1.obj", DataPath("Models/BiomeChaud/Props/"), 0.3f, ObjectType::HardObject, true, true);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderFlagFrance2;
		loaderFlagFrance2.Load(LoadParams{ "BiomeChaud_DrapeauFrance2.obj", DataPath("Models/BiomeChaud/Props/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderFlagFrance2, "BiomeChaud_DrapeauFrance2.obj", DataPath("Models/BiomeChaud/Props/"), 0.3f, ObjectType::HardObject, true, true);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitCones() {
		OBJLoader loader;
		loader.Load(LoadParams{ "BiomeChaud_Plots.obj", DataPath("Models/BiomeChaud/Props/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loader, "BiomeChaud_Plots.obj", DataPath("Models/BiomeChaud/Props/"), 0.2f, ObjectType::HardObject, true, true);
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
				*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmHouse(),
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
				*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmHouse2(),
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
				*OBJLoaderManager::GetInstance().GetLoaderBiomeWarmStore(),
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
		OBJLoader loader;

		loader = (randomCount == 0
			? *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmTree1()
			: *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmTree2());

		auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				loader,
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
