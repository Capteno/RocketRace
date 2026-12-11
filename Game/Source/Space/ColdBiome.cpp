#include "stdafx.h"
#include "Space/ColdBiome.h"

#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Resources/CreationWithBlender.h"
#include "Resources/OBJLoader.h"
#include "Resources/OBJLoaderManager.h"
#include "Space/Animals/Penguin.h"
#include "Space/Animals/PolarBear.h"
#include "Space/PlanetPlacement.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <climits>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// ==================================================================== OVERRIDE ====================================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::Init() {
		InitReliefs();				// Initialisation des reliefs
		InitMoon();
		InitDeathZones();			// Initialisation des zones amenant la mort du joueur (lac et lave)
		InitIcyTerrain();
		InitBuildings();			// Initialisation des batîments
		InitProps();				// Initialisation des objets "accessoires" : arbres, ballots de pailles ...
		InitAnimals();				// Initialisation des animaux
		InitTriggers();				// Initialisation des triggers
	}

	void ColdBiome::ReplaceAnimals() {
		ReplacePenguins();
		ReplacePolarBears();
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATIONS GÉNÉRALES ============================================================ //
	// ==================================================================================================================================================== //
	void ColdBiome::InitReliefs() {
		InitMountains();
		InitRocks();
		InitJump();
		InitExitWall();
	}

	void ColdBiome::InitMoon() {
		OBJLoader loaderMoon;

		loaderMoon.Load(LoadParams{ "moon.obj", DataPath("Models/Global/") });
		std::unique_ptr<MeshObject> directXOBJ = std::make_unique<MeshObject>(loaderMoon);
		directXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		backdrops.push_back(std::move(directXOBJ));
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

	void ColdBiome::InitBuildings() {
		InitHouses();
		InitIgloos();
		InitCastle();
		InitWalls();
	}

	void ColdBiome::InitProps() {
		InitForest();
		InitTrees();
		InitChristmasTrees();
		InitGifts();
		InitSnowman();

		//=== Barrieres ===//
		InitBarriers(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_RocheBarriere.txt", END_TURN_ROCK);
		InitBarriers(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_AvalancheBarriere.txt", END_TURN_AVALANCHE);
		//=== Petit cônes ===//
		InitSmallCones(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_RochePetitCone.txt", END_TURN_ROCK);
		InitSmallCones(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_AvalanchePetitCone.txt", END_TURN_AVALANCHE);
		//=== Grands cônes ===//
		InitBigCones(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_RocheGrandCone.txt", END_TURN_ROCK);
		InitBigCones(DataPath("Models/BlenderData/BiomeFroid/"), "BiomeFroid_AvalancheGrandCone.txt", END_TURN_AVALANCHE);

		OBJLoader loaderSnowmanSki1;
		loaderSnowmanSki1.Load(LoadParams{ "BiomeFroid_SnowmanSki1.obj", DataPath("Models/BiomeFroid/Props/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderSnowmanSki1, "BiomeFroid_SnowmanSki1.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderSnowmanSki2;
		loaderSnowmanSki2.Load(LoadParams{ "BiomeFroid_SnowmanSki2.obj", DataPath("Models/BiomeFroid/Props/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderSnowmanSki2, "BiomeFroid_SnowmanSki2.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderSkiPillar1;
		loaderSkiPillar1.Load(LoadParams{ "BiomeFroid_PilarSki1.obj", DataPath("Models/BiomeFroid/Props/") });
		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderSkiPillar1, "BiomeFroid_PilarSki1.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderSkiPillar2;
		loaderSkiPillar2.Load(LoadParams{ "BiomeFroid_PilarSki2.obj", DataPath("Models/BiomeFroid/Props/") });
		auto gameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(loaderSkiPillar2, "BiomeFroid_PilarSki2.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject4), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderPenguinFishing;
		loaderPenguinFishing.Load(LoadParams{ "BiomeFroid_PenguinPeche.obj", DataPath("Models/BiomeFroid/Animaux/") });
		auto gameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(loaderPenguinFishing, "BiomeFroid_PenguinPeche.obj", DataPath("Models/BiomeFroid/Animaux/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject5), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderWalrus;
		loaderWalrus.Load(LoadParams{ "BiomeFroid_Walrus.obj", DataPath("Models/BiomeFroid/Props/") });
		auto gameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(loaderWalrus, "BiomeFroid_Walrus.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject6), std::pair<int, int>(1, INT_MAX));

		InitFlags();
	}

	void ColdBiome::InitAnimals() {
		InitPenguins();
		InitBears();
	}

	void ColdBiome::InitBoostsAndMysteryBoxes() {
		EraseAllBoostsAndMysteryBoxes();
		InitBoosts(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Bolt.txt"), ObjectType::SuperSuperBoost, false);
		InitMysteryBoxes(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Malus.txt"), false);
		takenMysteryBoxCount = 0;

	}

	void ColdBiome::InitTriggers() {
		InitTriggChangeBiome();
		InitBoostsAndMysteryBoxes();
		InitTriggTunnel();
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES RELIEFS ============================================================ //
	// ==================================================================================================================================================== //

	void ColdBiome::InitMountains() {
		OBJLoader loaderMountain1;
		OBJLoader loaderMountain2;
		OBJLoader loaderMountain3;

		loaderMountain1.Load(LoadParams{ "BiomeFroid_Montagne1.obj", DataPath("Models/BiomeFroid/Montagnes/")});
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain1, "BiomeFroid_Montagne1.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		loaderMountain2.Load(LoadParams{ "BiomeFroid_Montagne2.obj", DataPath("Models/BiomeFroid/Montagnes/")});
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain2, "BiomeFroid_Montagne2.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		loaderMountain3.Load(LoadParams{ "BiomeFroid_Montagne3.obj", DataPath("Models/BiomeFroid/Montagnes/")});
		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain3, "BiomeFroid_Montagne3.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitRocks() {
		OBJLoader loaderRock1;
		OBJLoader loaderRock2;

		loaderRock1.Load(LoadParams{ "BiomeFroid_BigRock.obj", DataPath("Models/BiomeFroid/Roches/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRock1, "BiomeFroid_BigRock.obj", DataPath("Models/BiomeFroid/Roches/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, END_TURN_ROCK));

		loaderRock2.Load(LoadParams{ "BiomeFroid_Avalanche.obj", DataPath("Models/BiomeFroid/Roches/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRock2, "BiomeFroid_Avalanche.obj", DataPath("Models/BiomeFroid/Roches/"), 0.3f, ObjectType::Relief, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, END_TURN_AVALANCHE));
	}

	void ColdBiome::InitJump() {
		OBJLoader loaderJump;
		loaderJump.Load(LoadParams{ "BiomeFroid_Saut2.obj", DataPath("Models/BiomeFroid/Props/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderJump, "BiomeFroid_Saut.obj", DataPath("Models/BiomeFroid/Props/"), 0.0f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitExitWall() {
		OBJLoader loaderExitWall;

		loaderExitWall.Load(LoadParams{ "BiomeFroid_ExitWall.obj", DataPath("Models/BiomeFroid/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderExitWall, "BiomeFroid_ExitWall.obj", DataPath("Models/BiomeFroid/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
	// ==================================================================================================================================================== //
	void ColdBiome::InitHouses() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_House.txt"))) {
			OBJLoader loader;
			loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdHouse();

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					loader,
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

		OBJLoader loaderHouse1;
		loaderHouse1.Load(LoadParams{ "BiomeFroid_House1.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse1, "BiomeFroid_House1_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderHouse2;
		loaderHouse2.Load(LoadParams{ "BiomeFroid_House2.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse2, "BiomeFroid_House2_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderHouse3;
		loaderHouse3.Load(LoadParams{ "BiomeFroid_House3.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse3, "BiomeFroid_House3_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject3), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderHouse4;
		loaderHouse4.Load(LoadParams{ "BiomeFroid_House4.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse4, "BiomeFroid_House4_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject4), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderHouse5;
		loaderHouse5.Load(LoadParams{ "BiomeFroid_House5.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse5, "BiomeFroid_House5_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject5), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderMill;
		loaderMill.Load(LoadParams{ "BiomeFroid_Moulin.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMill, "BiomeFroid_Moulin_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject6), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderChurch;
		loaderChurch.Load(LoadParams{ "BiomeFroid_Church.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject7 = CreationWithBlender::CreateBiomeCollidersCooked(loaderChurch, "BiomeFroid_Church_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject7), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderWell1;
		loaderWell1.Load(LoadParams{ "BiomeFroid_Puit1.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject8 = CreationWithBlender::CreateBiomeCollidersCooked(loaderWell1, "BiomeFroid_Puit1_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject8), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderWell2;
		loaderWell2.Load(LoadParams{ "BiomeFroid_Puit2.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject9 = CreationWithBlender::CreateBiomeCollidersCooked(loaderWell2, "BiomeFroid_Puit2_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject9), std::pair<int, int>(1, INT_MAX));

	}

	void ColdBiome::InitIgloos() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Igloo.txt"))) {
			OBJLoader loader;
			loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdIgloo();

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					loader,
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
		OBJLoader loaderCastle;
		loaderCastle.Load(LoadParams{ "BiomeFroid_Chateau.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderCastle, "BiomeFroid_Chateau_collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitWalls() {
		InitWall1();
		InitWall2();
		InitWall3();
		InitWall4();
		InitWall5();
		InitTower1();
		InitTower2();
		InitTower3();
	}

	void ColdBiome::InitWall1() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall1();
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur1.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur1Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, ObjectType::HardObject, false);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitWall2() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall2();
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur2.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur2Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, ObjectType::HardObject, false);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitWall3() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall3();
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur3.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur3Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, ObjectType::HardObject, false);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitWall4() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall4();
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur4.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur4Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, ObjectType::HardObject, false);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitWall5() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall5();
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur5.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur5Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, ObjectType::HardObject, false);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitTower1() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdTower1();
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Tour1.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Tour1Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, ObjectType::HardObject, false);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitTower2() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdTower2();
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Tour2.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Tour2Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, ObjectType::HardObject, false);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	void ColdBiome::InitTower3() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdTower3();
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Tour3.txt"))) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Tour3Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, ObjectType::HardObject, false);
			colliders.emplace_back(std::move(gameObject), std::pair<int, int>(1, INT_MAX));
		}
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATION DES PROPS ============================================================= //
	// ==================================================================================================================================================== //

	void ColdBiome::InitForest() {
		for (const PxQuat& quat : ReadPlacements(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Sapin.txt"))) {
			std::vector<OBJLoader*> vecTrees = OBJLoaderManager::GetInstance().GetForestLoaders();
			const int randomCount = std::rand() % vecTrees.size();
			OBJLoader loader = *vecTrees[randomCount];
			PxVec3 size;
			if (randomCount == 0 || randomCount == 1 || randomCount == 2 || randomCount == 15) {
				size = PxVec3(1.1f, 4.0f, 1.1f);
			}
			else if (randomCount == 3 || randomCount == 4 || randomCount == 5 || randomCount == 6 || randomCount == 7 || randomCount == 8 || randomCount == 9 || randomCount == 13 || randomCount == 14 || randomCount == 17) {
				size = PxVec3(0.75f, 4.0f, 0.75f);
			}
			else if (randomCount == 10 || randomCount == 11) {
				size = PxVec3(1.25f, 4.0f, 1.25f);
			}
			else if (randomCount == 12) { //grosse souche arbre10
				size = PxVec3(1.5f, 1.5f, 1.5f);
			}
			else if (randomCount == 16) { //longue branche arbre14
				size = PxVec3(7.0f, 1.0f, 0.75f);
			}
			else if (randomCount == 18) { //longue souche arbre16
				size = PxVec3(2.0f, 2.0f, 3.5f);
			}
			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					loader,
					size,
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
			std::vector<OBJLoader*> vecTrees = OBJLoaderManager::GetInstance().GetTreeLoaders();
			const int randomCount = std::rand() % vecTrees.size();
			OBJLoader loader = *vecTrees[randomCount];

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					loader,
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
			OBJLoader loader;
			loader = *OBJLoaderManager::GetInstance().GetLoaderBiomeColdTreeChristmas();

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					loader,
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
			OBJLoader loader;
			loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdGift();

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					loader,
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
			OBJLoader loader;
			loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdSnowman();

			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					loader,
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
					*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdBarrier(),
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
		for (const PxQuat& quat : ReadPlacements(filePath+fileName)) {
			auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
					*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdSmallCone(),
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
					*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdBigCone(),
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
		OBJLoader loaderFlagQuebec1;
		loaderFlagQuebec1.Load(LoadParams{ "BiomeFroid_DrapeauQuebec1.obj", DataPath("Models/BiomeFroid/Drapeau/") });
		auto gameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderFlagQuebec1, "BiomeFroid_DrapeauQuebec1.obj", DataPath("Models/BiomeFroid/Drapeau/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject1), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderFlagQuebec2;
		loaderFlagQuebec2.Load(LoadParams{ "BiomeFroid_DrapeauQuebec2.obj", DataPath("Models/BiomeFroid/Drapeau/") });
		auto gameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderFlagQuebec2, "BiomeFroid_DrapeauQuebec2.obj", DataPath("Models/BiomeFroid/Drapeau/"), 0.3f, ObjectType::HardObject, true, false);
		colliders.emplace_back(std::move(gameObject2), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
	// ==================================================================================================================================================== //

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

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES TRIGGERS =========================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::InitTriggChangeBiome() {
		AddTrigger(TRANSFORM_TRIGGER_BA, ObjectType::ChangingBiome);
	}

	void ColdBiome::InitTriggTunnel() {
		//***
		AddTrigger(TRANSFORM_TRIGGER_TUNNEL_COLD_BA, ObjectType::EntryTunnel);
		AddTrigger(TRANSFORM_TRIGGER_TUNNEL_COLD_AB, ObjectType::ExitTunnel);
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CREATION ===================================================================== //
	// ==================================================================================================================================================== //

	// ============================= MAISON ============================= //

	void ColdBiome::CreateHouse(PxQuat quat) {

		const int randomCount = std::rand() % 2;

		if (randomCount == 0) { CreateHouse1(quat); }
		else { CreateHouse2(quat); }
	}

	void ColdBiome::CreateHouse1(PxQuat quat) {
		auto gameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdHouse(),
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
				*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdHouse(),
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

	// ======================== PENGUIN =========================//
	void ColdBiome::CreatePenguin(PxQuat quat) {
		const bool hasHat = std::rand() % 2 == 1;
		animals.push_back(std::make_unique<Penguin>(SurfaceTransform(quat, DIFF_RADIUS_PENGUIN), false, hasHat));
		penguins.push_back(animals.back().get());
	}

	void ColdBiome::CreateBear(PxQuat quat) {
		animals.push_back(std::make_unique<PolarBear>(SurfaceTransform(quat, DIFF_RADIUS_POLARBEAR), false));
		polarBears.push_back(animals.back().get());
	}

	// ==================================================================================================================================================== //
	// =================================================================== REPLACEMENT ==================================================================== //
	// ==================================================================================================================================================== //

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

	void ColdBiome::ReplaceBonusMalus() {
		EraseAllBoosts();
		InitBoosts(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Bolt.txt"), ObjectType::SuperSuperBoost, false);

		AddMysteryBoxes(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Malus.txt"), false);
		takenMysteryBoxCount = 0;
	}
} // namespace RocketRace
