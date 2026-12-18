#include "stdafx.h"
#include "Space/ColdBiome.h"

#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Render/MeshManager.h"
#include "Space/Animals/Penguin.h"
#include "Space/Animals/PolarBear.h"
#include "Space/CreationWithBlender.h"
#include "Space/PlanetPlacement.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"
#include "Utils/Random.h"

#include <PxPhysicsAPI.h>

#include <climits>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	namespace
	{
		constexpr const char* TREES_DIR = "Models/BiomeFroid/Arbres/";

		struct ForestTree
		{
			const char* file;
			PxVec3 colliderSize;	// demi-dimensions de la boîte de collision
		};

		// Tirés au hasard dans InitForest
		const ForestTree FOREST_TREES[] = {
			{ "BiomeFroid_Sapin.obj",				PxVec3(1.1f, 4.0f, 1.1f) },
			{ "BiomeFroid_ArbreSansFeuilles.obj",	PxVec3(1.1f, 4.0f, 1.1f) },
			{ "BiomeFroid_Spruce.obj",				PxVec3(1.1f, 4.0f, 1.1f) },
			{ "BiomeFroid_Arbre1.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre2.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre3.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre4.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre5.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre6.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre7.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre8.obj",				PxVec3(1.25f, 4.0f, 1.25f) },
			{ "BiomeFroid_Arbre9.obj",				PxVec3(1.25f, 4.0f, 1.25f) },
			{ "BiomeFroid_Arbre10.obj",				PxVec3(1.5f, 1.5f, 1.5f) },		// grosse souche
			{ "BiomeFroid_Arbre11.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre12.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre13.obj",				PxVec3(1.1f, 4.0f, 1.1f) },
			{ "BiomeFroid_Arbre14.obj",				PxVec3(7.0f, 1.0f, 0.75f) },	// longue branche
			{ "BiomeFroid_Arbre15.obj",				PxVec3(0.75f, 4.0f, 0.75f) },
			{ "BiomeFroid_Arbre16.obj",				PxVec3(2.0f, 2.0f, 3.5f) }		// longue souche
		};

		constexpr const char* ROW_TREES[] = { "BiomeFroid_Arbre1.obj", "BiomeFroid_Arbre5.obj", "BiomeFroid_Arbre6.obj", "BiomeFroid_Arbre7.obj" };
	}


	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::Init() {
		InitReliefs();
		InitMoon();
		InitDeathZones();
		InitIcyTerrain();
		InitBuildings();
		InitProps();
		InitAnimals();
		InitTriggers();
	}

	void ColdBiome::InitBoostsAndMysteryBoxes() {
		EraseAllBoostsAndMysteryBoxes();
		InitBoosts(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Bolt.txt"), ObjectType::SuperSuperBoost, false);
		InitMysteryBoxes(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Malus.txt"), false);
		takenMysteryBoxCount = 0;
	}

	// ==================================================================================================================================================== //
	// ================================================================= REMISE EN PLACE ================================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::ReplaceBonusMalus() {
		EraseAllBoosts();
		InitBoosts(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Bolt.txt"), ObjectType::SuperSuperBoost, false);

		AddMysteryBoxes(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Malus.txt"), false);
		takenMysteryBoxCount = 0;
	}

	void ColdBiome::ReplaceAnimals() {
		ReplacePenguins();
		ReplacePolarBears();
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES RELIEFS ============================================================ //
	// ==================================================================================================================================================== //

	void ColdBiome::InitReliefs() {
		InitMountains();
		InitRocks();
		InitJump();
		InitExitWall();
	}

	void ColdBiome::InitMountains() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Montagne1.obj", DataPath("Models/BiomeFroid/Montagnes/")), "BiomeFroid_Montagne1.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Montagne2.obj", DataPath("Models/BiomeFroid/Montagnes/")), "BiomeFroid_Montagne2.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Montagne3.obj", DataPath("Models/BiomeFroid/Montagnes/")), "BiomeFroid_Montagne3.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitRocks() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_BigRock.obj", DataPath("Models/BiomeFroid/Roches/")), "BiomeFroid_BigRock.obj", DataPath("Models/BiomeFroid/Roches/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, END_TURN_ROCK));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Avalanche.obj", DataPath("Models/BiomeFroid/Roches/")), "BiomeFroid_Avalanche.obj", DataPath("Models/BiomeFroid/Roches/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, END_TURN_AVALANCHE));
	}

	void ColdBiome::InitJump() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Saut2.obj", DataPath("Models/BiomeFroid/Props/")), "BiomeFroid_Saut.obj", DataPath("Models/BiomeFroid/Props/"), 0.0f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitExitWall() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_ExitWall.obj", DataPath("Models/BiomeFroid/")), "BiomeFroid_ExitWall.obj", DataPath("Models/BiomeFroid/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ====================================================== INITIALISATION DU DÉCOR ET DU TERRAIN ======================================================= //
	// ==================================================================================================================================================== //

	void ColdBiome::InitMoon() {
		std::unique_ptr<MeshObject> moonMesh = std::make_unique<MeshObject>(MeshManager::GetInstance().Get("moon.obj", DataPath("Models/Global/")));
		moonMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		backdrops.push_back(std::move(moonMesh));
	}

	void ColdBiome::InitDeathZones() {
		invTriggers.push_back(PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_GrosTrouCollider.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, ObjectType::DeadZone));
		invTriggers.push_back(PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_PetitTrouCollider.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, ObjectType::DeadZone));
		invTriggers.push_back(PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_MiniTrouCollider.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, ObjectType::DeadZone));
	}

	void ColdBiome::InitIcyTerrain() {
		invTriggers.push_back(PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_LacGlace.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, ObjectType::IceIn));
		invTriggers.push_back(PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_LacGlaceBordure.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, ObjectType::IceOut));
	}

	// ==================================================================================================================================================== //
	// =========================================================== INITIALISATION DES BÂTIMENTS =========================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::InitBuildings() {
		InitHouses();
		InitIgloos();
		InitCastle();
		InitWalls();
	}

	void ColdBiome::InitHouses() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_House.txt"))) {
			const Mesh& mesh = MeshManager::GetInstance().Get("BiomeFroid_House.obj", DataPath("Models/BiomeFroid/Maison/"));

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					mesh,
					PxVec3(5.9f, 4.0f, 6.0f),
					quat,
					0.5f,
					-0.3f,
					ObjectType::HardObject,
					false,
					true
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}

		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_House1.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_House1_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_House2.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_House2_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_House3.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_House3_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));

		auto gameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_House4.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_House4_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject4), std::pair<int, int>(1, INT_MAX));

		auto gameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_House5.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_House5_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject5), std::pair<int, int>(1, INT_MAX));

		auto gameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Moulin.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_Moulin_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject6), std::pair<int, int>(1, INT_MAX));

		auto gameObject7 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Church.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_Church_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject7), std::pair<int, int>(1, INT_MAX));

		auto gameObject8 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Puit1.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_Puit1_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject8), std::pair<int, int>(1, INT_MAX));

		auto gameObject9 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Puit2.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_Puit2_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject9), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitIgloos() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Igloo.txt"))) {
			const Mesh& mesh = MeshManager::GetInstance().Get("BiomeFroid_Igloo.obj", DataPath("Models/BiomeFroid/Maison/"));

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					mesh,
					PxVec3(5.9f, 4.0f, 6.0f),
					quat,
					0.5f,
					-0.3f,
					ObjectType::HardObject,
					false,
					true
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitCastle() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Chateau.obj", DataPath("Models/BiomeFroid/Maison/")), "BiomeFroid_Chateau_collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitWalls() {
		// Chaque élément : modèle <nom>.obj, collision <nom>Collider.obj, placements <nom>.txt
		constexpr std::string_view WALLS[] = {
			"BiomeFroid_Mur1", "BiomeFroid_Mur2", "BiomeFroid_Mur3", "BiomeFroid_Mur4", "BiomeFroid_Mur5",
			"BiomeFroid_Tour1", "BiomeFroid_Tour2", "BiomeFroid_Tour3"
		};

		const std::string wallsDir = DataPath("Models/BiomeFroid/Murs/");
		for (const std::string_view wall : WALLS) {
			const std::string name(wall);
			const Mesh& mesh = MeshManager::GetInstance().Get(name + ".obj", wallsDir);
			for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/" + name + ".txt"))) {
				auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(mesh, name + "Collider.obj", wallsDir, quat, -0.3f, ObjectType::HardObject, false);
				colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATION DES PROPS ============================================================= //
	// ==================================================================================================================================================== //

	void ColdBiome::InitProps() {
		InitForest();
		InitTrees();
		InitChristmasTrees();
		InitGifts();
		InitSnowman();

		// ===== Barrières =====
		InitBarriers(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_RocheBarriere.txt", END_TURN_ROCK);
		InitBarriers(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_AvalancheBarriere.txt", END_TURN_AVALANCHE);

		// ===== Petits cônes =====
		InitSmallCones(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_RochePetitCone.txt", END_TURN_ROCK);
		InitSmallCones(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_AvalanchePetitCone.txt", END_TURN_AVALANCHE);

		// ===== Grands cônes =====
		InitBigCones(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_RocheGrandCone.txt", END_TURN_ROCK);
		InitBigCones(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_AvalancheGrandCone.txt", END_TURN_AVALANCHE);

		// ===== Éléments uniques =====
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_SnowmanSki1.obj", DataPath("Models/BiomeFroid/Props/")), "BiomeFroid_SnowmanSki1.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_SnowmanSki2.obj", DataPath("Models/BiomeFroid/Props/")), "BiomeFroid_SnowmanSki2.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_PilarSki1.obj", DataPath("Models/BiomeFroid/Props/")), "BiomeFroid_PilarSki1.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));

		auto gameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_PilarSki2.obj", DataPath("Models/BiomeFroid/Props/")), "BiomeFroid_PilarSki2.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject4), std::pair<int, int>(1, INT_MAX));

		auto gameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_PenguinPeche.obj", DataPath("Models/BiomeFroid/Animaux/")), "BiomeFroid_PenguinPeche.obj", DataPath("Models/BiomeFroid/Animaux/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject5), std::pair<int, int>(1, INT_MAX));

		auto gameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_Walrus.obj", DataPath("Models/BiomeFroid/Props/")), "BiomeFroid_Walrus.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject6), std::pair<int, int>(1, INT_MAX));

		InitFlags();
	}

	void ColdBiome::InitForest() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Sapin.txt"))) {
			const ForestTree& tree = FOREST_TREES[Random::Int(0, static_cast<int>(std::size(FOREST_TREES)) - 1)];
			const Mesh& mesh = MeshManager::GetInstance().Get(tree.file, DataPath(TREES_DIR));

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					mesh,
					tree.colliderSize,
					quat,
					0.5f,
					-0.3f,
					ObjectType::HardObject,
					false,
					true
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitTrees() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Rowtree.txt"))) {
			const int randomCount = Random::Int(0, static_cast<int>(std::size(ROW_TREES)) - 1);
			const Mesh& mesh = MeshManager::GetInstance().Get(ROW_TREES[randomCount], DataPath(TREES_DIR));

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					mesh,
					PxVec3(1.1f, 4.0f, 1.1f),
					quat,
					0.5f,
					-0.3f,
					ObjectType::HardObject,
					false,
					true
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitChristmasTrees() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_ArbreNoel.txt"))) {
			const Mesh& mesh = MeshManager::GetInstance().Get("BiomeFroid_ArbreNoel.obj", DataPath("Models/BiomeFroid/Props/"));

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					mesh,
					PxVec3(4.0f, 4.0f, 4.0f),
					quat,
					0.5f,
					-0.3f,
					ObjectType::HardObject,
					false,
					true
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitGifts() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Gift.txt"))) {
			const Mesh& mesh = MeshManager::GetInstance().Get("BiomeFroid_Gift.obj", DataPath("Models/BiomeFroid/Props/"));

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					mesh,
					PxVec3(1.0f, 1.0f, 1.0f),
					quat,
					0.5f,
					-0.3f,
					ObjectType::HardObject,
					false,
					true
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitSnowman() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Snowman.txt"))) {
			const Mesh& mesh = MeshManager::GetInstance().Get("BiomeFroid_Snowman.obj", DataPath("Models/BiomeFroid/Props/"));

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					mesh,
					PxVec3(1.2f, 1.2f, 1.2f),
					quat,
					0.5f,
					-0.3f,
					ObjectType::HardObject,
					false,
					true
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitBarriers(std::string filePath, std::string fileName, int endTurn) {
		for (const PxQuat& quat : ReadPlacements(filePath + fileName)) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					MeshManager::GetInstance().Get("BiomeFroid_Barriere.obj", DataPath("Models/BiomeFroid/Travaux/")),
					PxVec3(0.75f, 1.5f, 4.0f),
					quat,
					0.5f,
					+0.0f,
					ObjectType::HardObject,
					false,
					false
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, endTurn));
		}
	}

	void ColdBiome::InitSmallCones(std::string filePath, std::string fileName, int endTurn) {
		for (const PxQuat& quat : ReadPlacements(filePath + fileName)) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					MeshManager::GetInstance().Get("BiomeFroid_PetitCone.obj", DataPath("Models/BiomeFroid/Travaux/")),
					PxVec3(0.75f, 0.75f, 0.75f),
					quat,
					0.5f,
					+0.0f,
					ObjectType::HardObject,
					false,
					false
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, endTurn));
		}
	}

	void ColdBiome::InitBigCones(std::string filePath, std::string fileName, int endTurn) {
		for (const PxQuat& quat : ReadPlacements(filePath + fileName)) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					MeshManager::GetInstance().Get("BiomeFroid_GrandCone.obj", DataPath("Models/BiomeFroid/Travaux/")),
					PxVec3(1.0f, 1.0f, 1.0f),
					quat,
					0.5f,
					+0.0f,
					ObjectType::HardObject,
					false,
					false
				);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, endTurn));
		}
	}

	void ColdBiome::InitFlags() {
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_DrapeauQuebec1.obj", DataPath("Models/BiomeFroid/Drapeau/")), "BiomeFroid_DrapeauQuebec1.obj", DataPath("Models/BiomeFroid/Drapeau/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(MeshManager::GetInstance().Get("BiomeFroid_DrapeauQuebec2.obj", DataPath("Models/BiomeFroid/Drapeau/")), "BiomeFroid_DrapeauQuebec2.obj", DataPath("Models/BiomeFroid/Drapeau/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ===================================================================== ANIMAUX ====================================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::InitAnimals() {
		InitPenguins();
		InitBears();
	}

	void ColdBiome::InitPenguins() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Penguin.txt"))) {
			CreatePenguin(quat);
		}
	}

	void ColdBiome::InitBears() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_PolarBear.txt"))) {
			CreateBear(quat);
		}
	}

	void ColdBiome::CreatePenguin(PxQuat quat) {
		const bool hasHat = Random::Int(0, 1) == 1;
		animals.push_back(std::make_unique<Penguin>(SurfaceTransform(quat, DIFF_RADIUS_PENGUIN), false, hasHat));
		penguins.push_back(animals.back().get());
	}

	void ColdBiome::CreateBear(PxQuat quat) {
		animals.push_back(std::make_unique<PolarBear>(SurfaceTransform(quat, DIFF_RADIUS_POLARBEAR), false));
		polarBears.push_back(animals.back().get());
	}

	void ColdBiome::ReplacePenguins() {
		const std::vector<PxQuat> quats = ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Penguin.txt"));
		for (size_t idx = 0; idx < quats.size(); ++idx) {
			ResetAnimal(*penguins[idx], SurfaceTransform(quats[idx], DIFF_RADIUS_PENGUIN));
		}
	}

	void ColdBiome::ReplacePolarBears() {
		const std::vector<PxQuat> quats = ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_PolarBear.txt"));
		for (size_t idx = 0; idx < quats.size(); ++idx) {
			ResetAnimal(*polarBears[idx], SurfaceTransform(quats[idx], DIFF_RADIUS_POLARBEAR));
		}
	}

	// ==================================================================================================================================================== //
	// =========================================================== INITIALISATION DES TRIGGERS ============================================================ //
	// ==================================================================================================================================================== //

	void ColdBiome::InitTriggers() {
		InitTriggChangeBiome();
		InitBoostsAndMysteryBoxes();
		InitTriggTunnel();
	}

	void ColdBiome::InitTriggChangeBiome() {
		AddTrigger(TRANSFORM_TRIGGER_BA, ObjectType::ChangingBiome);
	}

	void ColdBiome::InitTriggTunnel() {
		AddTrigger(TRANSFORM_TRIGGER_TUNNEL_COLD_BA, ObjectType::EntryTunnel);
		AddTrigger(TRANSFORM_TRIGGER_TUNNEL_COLD_AB, ObjectType::ExitTunnel);
	}

	// ==================================================================================================================================================== //
	// =============================================================== CRÉATION DES MAISONS =============================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::CreateHouse(PxQuat quat) {
		const int randomCount = Random::Int(0, 1);

		if (randomCount == 0) { CreateHouse1(quat); }
		else { CreateHouse2(quat); }
	}

	void ColdBiome::CreateHouse1(PxQuat quat) {
		auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				MeshManager::GetInstance().Get("BiomeFroid_House.obj", DataPath("Models/BiomeFroid/Maison/")),
				HITBOX_SIZE_HOUSE_1,
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				DIFF_RADIUS_HOUSE_1,
				ObjectType::HardObject,
				false,
				true
			);
		colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::CreateHouse2(PxQuat quat) {
		auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				MeshManager::GetInstance().Get("BiomeFroid_House.obj", DataPath("Models/BiomeFroid/Maison/")),
				HITBOX_SIZE_HOUSE_2,
				PxQuat(quat.x, quat.y, -quat.z, quat.w),
				0.5f,
				DIFF_RADIUS_HOUSE_2,
				ObjectType::HardObject,
				false,
				true
			);
		colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
	}
} // namespace RocketRace
