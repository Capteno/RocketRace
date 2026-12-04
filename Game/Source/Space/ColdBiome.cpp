#include "stdafx.h"
#include "Space/ColdBiome.h"

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/TypeObject.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Resources/CreationWithBlender.h"
#include "Resources/OBJLoader.h"
#include "Resources/OBJLoaderManager.h"
#include "Space/Animals/Penguin.h"
#include "Space/Animals/PolarBear.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <climits>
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
	// ==================================================================================================================================================== //
	// ====================================================================== GETTERS ===================================================================== //
	// ==================================================================================================================================================== //
	std::vector <DynamicMeshObject*> ColdBiome::GetPenguins() {
		std::vector <DynamicMeshObject*> penguins;
		for (auto& animal : animals) {
			if (auto* penguin = dynamic_cast<Penguin*>(animal.get())) {
				penguins.push_back(penguin);
			}
		}
		return penguins;
	}

	std::vector <DynamicMeshObject*> ColdBiome::GetPolarBears() {
		std::vector <DynamicMeshObject*> bears;
		for (auto& animal : animals) {
			if (auto* bear = dynamic_cast<PolarBear*>(animal.get())) {
				bears.push_back(bear);
			}
		}
		return bears;
	}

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
		std::unique_ptr<MeshObject> pDirectXOBJ = std::make_unique<MeshObject>(loaderMoon);
		pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		backSets.push_back(std::make_unique<DirectXMeshObject>(std::move(pDirectXOBJ)));
	}

	void ColdBiome::InitDeathZones() {
		PxRigidStatic* pLakeRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_GrosTrouCollider.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, STypeObject::eDeadZone);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pLakeRigidStatic));

		PxRigidStatic* pSmallLakeRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_PetitTrouCollider.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, STypeObject::eDeadZone);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pSmallLakeRigidStatic));

		PxRigidStatic* pMiniLakeRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_MiniTrouCollider.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, STypeObject::eDeadZone);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pMiniLakeRigidStatic));
	}

	void ColdBiome::InitIcyTerrain() {
		PxRigidStatic* pLakeRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_LacGlace.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, STypeObject::eIceIn);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pLakeRigidStatic));

		PxRigidStatic* pLakeBorderRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_LacGlaceBordure.obj", DataPath("Models/BiomeFroid/Lac/"), 0.0f, false, STypeObject::eIceOut);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pLakeBorderRigidStatic));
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
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderSnowmanSki1, "BiomeFroid_SnowmanSki1.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderSnowmanSki2;
		loaderSnowmanSki2.Load(LoadParams{ "BiomeFroid_SnowmanSki2.obj", DataPath("Models/BiomeFroid/Props/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderSnowmanSki2, "BiomeFroid_SnowmanSki2.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderPilarSki1;
		loaderPilarSki1.Load(LoadParams{ "BiomeFroid_PilarSki1.obj", DataPath("Models/BiomeFroid/Props/") });
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderPilarSki1, "BiomeFroid_PilarSki1.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderPilarSki2;
		loaderPilarSki2.Load(LoadParams{ "BiomeFroid_PilarSki2.obj", DataPath("Models/BiomeFroid/Props/") });
		auto pGameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(loaderPilarSki2, "BiomeFroid_PilarSki2.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject4), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderPenguinFishing;
		loaderPenguinFishing.Load(LoadParams{ "BiomeFroid_PenguinPeche.obj", DataPath("Models/BiomeFroid/Animaux/") });
		auto pGameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(loaderPenguinFishing, "BiomeFroid_PenguinPeche.obj", DataPath("Models/BiomeFroid/Animaux/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject5), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderWalrus;
		loaderWalrus.Load(LoadParams{ "BiomeFroid_Walrus.obj", DataPath("Models/BiomeFroid/Props/") });
		auto pGameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(loaderWalrus, "BiomeFroid_Walrus.obj", DataPath("Models/BiomeFroid/Props/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject6), std::pair<int, int>(1, INT_MAX));

		InitFlags();
	}

	void ColdBiome::InitAnimals() {
		InitPenguins();
		InitBears();
	}

	void ColdBiome::InitBoostsMysteries() {
		EraseAllBoostsMysteries();
		InitBoosts(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Bolt.txt"), STypeObject::eTriggerSuperSuperBoost, false);
		InitMysteriesBox(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Malus.txt"), false);
		nbMysterieBoxTaken = 0;

	}

	void ColdBiome::InitTriggers() {
		InitTriggChangeBiome();
		InitBoostsMysteries();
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
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain1, "BiomeFroid_Montagne1.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		loaderMountain2.Load(LoadParams{ "BiomeFroid_Montagne2.obj", DataPath("Models/BiomeFroid/Montagnes/")});
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain2, "BiomeFroid_Montagne2.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		loaderMountain3.Load(LoadParams{ "BiomeFroid_Montagne3.obj", DataPath("Models/BiomeFroid/Montagnes/")});
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain3, "BiomeFroid_Montagne3.obj", DataPath("Models/BiomeFroid/Montagnes/"), 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitRocks() {
		OBJLoader loaderRock1;
		OBJLoader loaderRock2;

		loaderRock1.Load(LoadParams{ "BiomeFroid_BigRock.obj", DataPath("Models/BiomeFroid/Roches/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRock1, "BiomeFroid_BigRock.obj", DataPath("Models/BiomeFroid/Roches/"), 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, END_TURN_ROCK));

		loaderRock2.Load(LoadParams{ "BiomeFroid_Avalanche.obj", DataPath("Models/BiomeFroid/Roches/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRock2, "BiomeFroid_Avalanche.obj", DataPath("Models/BiomeFroid/Roches/"), 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, END_TURN_AVALANCHE));
	}

	void ColdBiome::InitJump() {
		OBJLoader loaderJump;
		loaderJump.Load(LoadParams{ "BiomeFroid_Saut2.obj", DataPath("Models/BiomeFroid/Props/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderJump, "BiomeFroid_Saut.obj", DataPath("Models/BiomeFroid/Props/"), 0.0f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::InitExitWall() {
		OBJLoader loaderExitWall;

		loaderExitWall.Load(LoadParams{ "BiomeFroid_ExitWall.obj", DataPath("Models/BiomeFroid/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderExitWall, "BiomeFroid_ExitWall.obj", DataPath("Models/BiomeFroid/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
	// ==================================================================================================================================================== //
	void ColdBiome::InitHouses() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_House.txt"));

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				OBJLoader loader;
				loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdHouse();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						loader,
						PxVec3(5.9f, 4.0f, 6.0f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						-0.3f,
						STypeObject::eHardObject,
						false,
						true
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();

		OBJLoader loaderHouse1;
		loaderHouse1.Load(LoadParams{ "BiomeFroid_House1.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse1, "BiomeFroid_House1_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderHouse2;
		loaderHouse2.Load(LoadParams{ "BiomeFroid_House2.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse2, "BiomeFroid_House2_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderHouse3;
		loaderHouse3.Load(LoadParams{ "BiomeFroid_House3.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse3, "BiomeFroid_House3_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderHouse4;
		loaderHouse4.Load(LoadParams{ "BiomeFroid_House4.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse4, "BiomeFroid_House4_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject4), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderHouse5;
		loaderHouse5.Load(LoadParams{ "BiomeFroid_House5.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(loaderHouse5, "BiomeFroid_House5_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject5), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderMill;
		loaderMill.Load(LoadParams{ "BiomeFroid_Moulin.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMill, "BiomeFroid_Moulin_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject6), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderChurch;
		loaderChurch.Load(LoadParams{ "BiomeFroid_Church.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject7 = CreationWithBlender::CreateBiomeCollidersCooked(loaderChurch, "BiomeFroid_Church_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject7), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderWell1;
		loaderWell1.Load(LoadParams{ "BiomeFroid_Puit1.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject8 = CreationWithBlender::CreateBiomeCollidersCooked(loaderWell1, "BiomeFroid_Puit1_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject8), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderWell2;
		loaderWell2.Load(LoadParams{ "BiomeFroid_Puit2.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject9 = CreationWithBlender::CreateBiomeCollidersCooked(loaderWell2, "BiomeFroid_Puit2_Collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject9), std::pair<int, int>(1, INT_MAX));

	}

	void ColdBiome::InitIgloos() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Igloo.txt"));

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				OBJLoader loader;
				loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdIgloo();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						loader,
						PxVec3(5.9f, 4.0f, 6.0f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						-0.3f,
						STypeObject::eHardObject,
						false,
						true
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitCastle() {
		OBJLoader loaderCastle;
		loaderCastle.Load(LoadParams{ "BiomeFroid_Chateau.obj", DataPath("Models/BiomeFroid/Maison/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderCastle, "BiomeFroid_Chateau_collider.obj", DataPath("Models/BiomeFroid/Maison/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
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
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur1.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur1Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitWall2() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall2();
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur2.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur2Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitWall3() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall3();
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur3.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur3Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitWall4() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall4();
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur4.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur4Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitWall5() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdWall5();
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Mur5.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Mur5Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitTower1() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdTower1();
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Tour1.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Tour1Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitTower2() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdTower2();
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Tour2.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Tour2Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitTower3() {
		OBJLoader loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdTower3();
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Tour3.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(loader, "BiomeFroid_Tour3Collider.obj", DataPath("Models/BiomeFroid/Murs/"), quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATION DES PROPS ============================================================= //
	// ==================================================================================================================================================== //

	void ColdBiome::InitForest() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Sapin.txt"));

		if (!file.is_open()) {
			return;
		}

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				std::vector<OBJLoader*> vecTrees = OBJLoaderManager::GetInstance().GetForestLoaders();
				const int nbRandom = std::rand() % vecTrees.size();
				OBJLoader loader = *vecTrees[nbRandom];
				PxVec3 size;
				if (nbRandom == 0 || nbRandom == 1 || nbRandom == 2 || nbRandom == 15) {
					size = PxVec3(1.1f, 4.0f, 1.1f);
				}
				else if (nbRandom == 3 || nbRandom == 4 || nbRandom == 5 || nbRandom == 6 || nbRandom == 7 || nbRandom == 8 || nbRandom == 9 || nbRandom == 13 || nbRandom == 14 || nbRandom == 17) {
					size = PxVec3(0.75f, 4.0f, 0.75f);
				}
				else if (nbRandom == 10 || nbRandom == 11) {
					size = PxVec3(1.25f, 4.0f, 1.25f);
				}
				else if (nbRandom == 12) { //grosse souche arbre10
					size = PxVec3(1.5f, 1.5f, 1.5f);
				}
				else if (nbRandom == 16) { //longue branche arbre14
					size = PxVec3(7.0f, 1.0f, 0.75f);
				}
				else if (nbRandom == 18) { //longue souche arbre16
					size = PxVec3(2.0f, 2.0f, 3.5f);
				}
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						loader,
						size,
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						-0.3f,
						STypeObject::eHardObject,
						false,
						true
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitTrees() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Rowtree.txt"));

		if (!file.is_open()) {
			return;
		}

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				std::vector<OBJLoader*> vecTrees = OBJLoaderManager::GetInstance().GetTreeLoaders();
				const int nbRandom = std::rand() % vecTrees.size();
				OBJLoader loader = *vecTrees[nbRandom];

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						loader,
						PxVec3(1.1f, 4.0f, 1.1f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						-0.3f,
						STypeObject::eHardObject,
						false,
						true
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitChristmasTrees() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_ArbreNoel.txt"));

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				OBJLoader loader;
				loader = *OBJLoaderManager::GetInstance().GetLoaderBiomeColdTreeChristmas();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						loader,
						PxVec3(4.0f, 4.0f, 4.0f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						-0.3f,
						STypeObject::eHardObject,
						false,
						true
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitGifts() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Gift.txt"));

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				OBJLoader loader;
				loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdGift();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						loader,
						PxVec3(1.0f, 1.0f, 1.0f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						-0.3f,
						STypeObject::eHardObject,
						false,
						true
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitSnowman() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Snowman.txt"));

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				OBJLoader loader;
				loader = *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdSnowman();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						loader,
						PxVec3(1.2f, 1.2f, 1.2f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						-0.3f,
						STypeObject::eHardObject,
						false,
						true
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void ColdBiome::InitBarriers(std::string filePath, std::string fileName, int endTurn) {
		std::ifstream file(filePath + fileName);
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;
			if (lineStream >> rotX >> rotY >> rotZ) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdBarrier(),
						PxVec3(0.75f, 1.5f, 4.0f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						+0.0f,
						STypeObject::eHardObject,
						false,
						false
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, endTurn));
			}
		}
		file.close();
	}

	void ColdBiome::InitSmallCones(std::string filePath, std::string fileName, int endTurn) {
		std::ifstream file(filePath+fileName);
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;
			if (lineStream >> rotX >> rotY >> rotZ) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdSmallCone(),
						PxVec3(0.75f, 0.75f, 0.75f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						+0.0f,
						STypeObject::eHardObject,
						false,
						false
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, endTurn));
			}
		}
		file.close();
	}

	void ColdBiome::InitBigCones(std::string filePath, std::string fileName, int endTurn) {
		std::ifstream file(filePath + fileName);
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;
			if (lineStream >> rotX >> rotY >> rotZ) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdBigCone(),
						PxVec3(1.0f, 1.0f, 1.0f),
						PxQuat(rotX, rotY, rotZ, 1.0f),
						0.5f,
						+0.0f,
						STypeObject::eHardObject,
						false,
						false
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, endTurn));
			}
		}
		file.close();
	}

	void ColdBiome::InitFlags() {
		OBJLoader loaderFlagQuebec1;
		loaderFlagQuebec1.Load(LoadParams{ "BiomeFroid_DrapeauQuebec1.obj", DataPath("Models/BiomeFroid/Drapeau/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderFlagQuebec1, "BiomeFroid_DrapeauQuebec1.obj", DataPath("Models/BiomeFroid/Drapeau/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderFlagQuebec2;
		loaderFlagQuebec2.Load(LoadParams{ "BiomeFroid_DrapeauQuebec2.obj", DataPath("Models/BiomeFroid/Drapeau/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderFlagQuebec2, "BiomeFroid_DrapeauQuebec2.obj", DataPath("Models/BiomeFroid/Drapeau/"), 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
	// ==================================================================================================================================================== //

	void ColdBiome::InitPenguins() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Penguin.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				CreatePenguin(PxQuat(rotX, rotY, rotZ, 1.0f));
			}
		}
		file.close();
	}

	void ColdBiome::InitBears() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_PolarBear.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				CreateBear(PxQuat(rotX, rotY, rotZ, 1.0f));
			}
		}
		file.close();
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES TRIGGERS =========================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::InitTriggChangeBiome() {
		PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);

		if (pPhysXtriggChangBiome != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggChangBiome));
		}
	}

	void ColdBiome::InitTriggTunnel() {
		//***
		PxRigidStatic* pPhysXtriggTunnel1 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_COLD_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerEntryTunnel);

		if (pPhysXtriggTunnel1 != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel1);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggTunnel1));
		}

		PxRigidStatic* pPhysXtriggTunnel2 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_COLD_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerExitTunnel);

		if (pPhysXtriggTunnel2 != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel2);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggTunnel2));
		}
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CREATION ===================================================================== //
	// ==================================================================================================================================================== //

	// ============================= MAISON ============================= //

	void ColdBiome::CreateHouse(PxQuat quat) {

		const int nbRandom = std::rand() % 2;

		if (nbRandom == 0) { CreateHouse1(quat); }
		else { CreateHouse2(quat); }
	}

	void ColdBiome::CreateHouse1(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdHouse(),
				HITBOX_SIZE_HOUSE_1,
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				DIFF_RADIUS_HOUSE_1,
				STypeObject::eHardObject,
				false,
				true
			);
		colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
	}

	void ColdBiome::CreateHouse2(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeColdHouse(),
				HITBOX_SIZE_HOUSE_2,
				PxQuat(quat.x, quat.y, -quat.z, quat.w),
				0.5f,
				DIFF_RADIUS_HOUSE_2,
				STypeObject::eHardObject,
				false,
				true
			);
		colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
	}

	// ======================== PENGUIN =========================//
	void ColdBiome::CreatePenguin(PxQuat quat) {
		const PxVec3 centerToPosPenguin = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionPenguin = centerToPosPenguin * (RADIUS_PLANET + DIFF_RADIUS_PENGUIN);
		const PxQuat rotationPenguin = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosPenguin);

		const bool withHat = std::rand() % 2 == 1;
		animals.push_back(std::make_unique<Penguin>(PxTransform(positionPenguin, rotationPenguin), false, withHat));
	}

	void ColdBiome::CreateBear(PxQuat quat) {
		const PxVec3 centerToPosBear = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionBear = centerToPosBear * (RADIUS_PLANET + DIFF_RADIUS_POLARBEAR);
		const PxQuat rotationBear = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosBear);

		animals.push_back(std::make_unique<PolarBear>(PxTransform(positionBear, rotationBear), false));
	}

	// ==================================================================================================================================================== //
	// =================================================================== REPLACEMENT ==================================================================== //
	// ==================================================================================================================================================== //

	void ColdBiome::ReplacePenguins() {
		std::vector<DynamicMeshObject*> penguins = GetPenguins();

		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Penguin.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		unsigned int idx = 0;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {

				const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(PxQuat(rotX, rotY, rotZ, 1.0f));
				const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + DIFF_RADIUS_PENGUIN);
				const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

				const PxTransform transform(positionOBJ, rotation);
				penguins[idx]->GetRigidDynamic()->setGlobalPose(transform);

				PxRigidDynamic* dynamicActor = penguins[idx]->GetRigidDynamic()->is<PxRigidDynamic>();

				if (dynamicActor) {
					dynamicActor->setLinearVelocity(PxVec3(0.0f, 0.0f, 0.0f));
					dynamicActor->setAngularVelocity(PxVec3(0.0f, 0.0f, 0.0f));
				}
			}
			++idx;
		}
		file.close();
	}

	void ColdBiome::ReplacePolarBears() {
		std::vector<DynamicMeshObject*> bears = GetPolarBears();

		std::ifstream file(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_PolarBear.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		unsigned int idx = 0;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {

				const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(PxQuat(rotX, rotY, rotZ, 1.0f));
				const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + DIFF_RADIUS_PENGUIN);
				const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

				const PxTransform transform(positionOBJ, rotation);
				bears[idx]->GetRigidDynamic()->setGlobalPose(transform);

				PxRigidDynamic* dynamicActor = bears[idx]->GetRigidDynamic()->is<PxRigidDynamic>();

				if (dynamicActor) {
					dynamicActor->setLinearVelocity(PxVec3(0.0f, 0.0f, 0.0f));
					dynamicActor->setAngularVelocity(PxVec3(0.0f, 0.0f, 0.0f));
				}
			}
			++idx;
		}
		file.close();
	}

	void ColdBiome::ReplaceBonusMalus() {
		EraseAllBoosts();
		InitBoosts(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Bolt.txt"), STypeObject::eTriggerSuperSuperBoost, false);

		AddMysteriesBox(DataPath("Models/BlenderData/BiomeFroid/BiomeFroid_Malus.txt"), false);
		nbMysterieBoxTaken = 0;
	}
} // namespace RocketRace
