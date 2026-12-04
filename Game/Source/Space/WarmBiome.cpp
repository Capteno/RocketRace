#include "stdafx.h"
#include "Space/WarmBiome.h"

#include "GameObject/DynamicMeshObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/TypeObject.h"
#include "PhysX/PhysXManager.h"
#include "Resources/CreationWithBlender.h"
#include "Resources/OBJLoader.h"
#include "Resources/OBJLoaderManager.h"
#include "Space/Animals/Cow.h"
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

using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// ====================================================================== GETTERS ===================================================================== //
	// ==================================================================================================================================================== //

	std::vector <DynamicMeshObject*> WarmBiome::GetCows() {
		std::vector <DynamicMeshObject*> cows;
		for (auto& animal : animals) {
			if (auto* cow = dynamic_cast<Cow*>(animal.get())) {
				cows.push_back(cow);
			}
		}
		return cows;
	}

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
		//InitPlots();
	}

	void WarmBiome::InitAnimals() {
		InitCows();
	}

	void WarmBiome::InitBoostsMysteries() {
		EraseAllBoostsMysteries();
		InitBoosts(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Bonus.txt"), STypeObject::eTriggerSuperBoost, true);
		InitMysteriesBox(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_MysteriesBox.txt"), true);
		nbMysterieBoxTaken = 0;
	}

	void WarmBiome::InitTriggers() {
		InitTriggChangeBiome();
		InitBoostsMysteries();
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
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain1, "BiomeChaud_Montagne1.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		loaderMountain2.Load(LoadParams{ "BiomeChaud_Montagne2.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain2, "BiomeChaud_Montagne2.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		loaderMountain3.Load(LoadParams{ "BiomeChaud_Montagne3.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain3, "BiomeChaud_Montagne3.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));

		loaderMountain4.Load(LoadParams{ "BiomeChaud_Montagne4.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto pGameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain4, "BiomeChaud_Montagne4.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject4), std::pair<int, int>(1, INT_MAX));

		loaderMountain5.Load(LoadParams{ "BiomeChaud_Montagne5.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/") });
		auto pGameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(loaderMountain5, "BiomeChaud_Montagne5.obj", DataPath("Models/BiomeChaud/Reliefs/Montagnes/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject5), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitMountainsArches() {
		OBJLoader loaderArch1;
		OBJLoader loaderArch2;

		loaderArch1.Load(LoadParams{ "BiomeChaud_Arche1.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderArch1, "BiomeChaud_Arche1.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		loaderArch2.Load(LoadParams{ "BiomeChaud_Arche2.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderArch2, "BiomeChaud_Arche2.obj", DataPath("Models/BiomeChaud/Reliefs/Arches/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitBridges() {
		OBJLoader loaderBridge1;
		OBJLoader loaderBridge2;

		loaderBridge1.Load(LoadParams{ "BiomeChaud_Pont1.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderBridge1, "BiomeChaud_Pont1.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		loaderBridge2.Load(LoadParams{ "BiomeChaud_Pont2.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderBridge2, "BiomeChaud_Pont2.obj", DataPath("Models/BiomeChaud/Reliefs/Ponts/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitJumps() {
		OBJLoader loaderJump1;

		loaderJump1.Load(LoadParams{ "BiomeChaud_Saut1.obj", DataPath("Models/BiomeChaud/Reliefs/Jumps/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderJump1, "BiomeChaud_Saut1.obj", DataPath("Models/BiomeChaud/Reliefs/Jumps/"), 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitExitWall() {
		OBJLoader loaderExitWall;
		loaderExitWall.Load(LoadParams{ "BiomeChaud_ExitWall.obj", DataPath("Models/BiomeChaud/Reliefs/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderExitWall, "BiomeChaud_ExitWall.obj", DataPath("Models/BiomeChaud/Reliefs/"), 0.3f, STypeObject::eHardObject, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::InitLava() {
		OBJLoader loaderLava;
		loaderLava.Load(LoadParams{ "BiomeChaud_Lave.obj", DataPath("Models/BiomeChaud/DeathZones/Lave/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderLava, "BiomeChaud_Lave.obj", DataPath("Models/BiomeChaud/DeathZones/Lave/"), 4.3f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(3, INT_MAX));
	}

	void WarmBiome::InitWaterZones() {
		OBJLoader loaderLake1;
		OBJLoader loaderLake2;
		OBJLoader loaderRiver11;
		OBJLoader loaderRiver12;
		OBJLoader loaderRiver21;
		OBJLoader loaderRiver22;

		loaderLake1.Load(LoadParams{ "BiomeChaud_Lac1.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderLake1, "BiomeChaud_Lac1.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/"), 0.0f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		loaderLake2.Load(LoadParams{ "BiomeChaud_Lac2.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderLake2, "BiomeChaud_Lac2.obj", DataPath("Models/BiomeChaud/DeathZones/Lac/"), 0.0f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		loaderRiver11.Load(LoadParams{ "BiomeChaud_Riviere1-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/") });
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRiver11, "BiomeChaud_Riviere1-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 0.3f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));

		loaderRiver12.Load(LoadParams{ "BiomeChaud_Riviere1-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/") });
		auto pGameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRiver12, "BiomeChaud_Riviere1-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 0.3f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject4), std::pair<int, int>(1, INT_MAX));

		loaderRiver21.Load(LoadParams{ "BiomeChaud_Riviere2-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/") });
		auto pGameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRiver21, "BiomeChaud_Riviere2-1.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 1.5f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject5), std::pair<int, int>(1, INT_MAX));

		loaderRiver22.Load(LoadParams{ "BiomeChaud_Riviere2-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/") });
		auto pGameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(loaderRiver21, "BiomeChaud_Riviere2-2.obj", DataPath("Models/BiomeChaud/DeathZones/Riviere/"), 1.5f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject6), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::InitHouses() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeChaud/Biomechaud_Maison.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY;
			if (lineStream >> rotX >> rotY) {
				CreateHouse(PxQuat(rotX, rotY, 0.0f, 1.0f));
			}
		}
		file.close();
	}

	void WarmBiome::InitStores() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeChaud/Biomechaud_Store.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY;

			if (lineStream >> rotX >> rotY) {
				CreateStore(PxQuat(rotX, rotY, 0.0f, 1.0f));
			}
		}
		file.close();
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATION DES PROPS ============================================================= //
	// ==================================================================================================================================================== //

	void WarmBiome::InitTrees() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Arbre.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY;

			if (lineStream >> rotX >> rotY) {
				CreateTree(PxQuat(rotX, rotY, 0.0f, 1.0f), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();

		std::ifstream fileTemp(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_ArbreTemp.txt"));
		if (!fileTemp.is_open()) { return; }

		std::string lineTemp;
		while (std::getline(fileTemp, lineTemp)) {
			std::istringstream lineStream(lineTemp);
			float rotX, rotY;

			if (lineStream >> rotX >> rotY) {
				CreateTree(PxQuat(rotX, rotY, 0.0f, 1.0f), std::pair<int, int>(1, 1));
			}
		}
		fileTemp.close();
	}

	void WarmBiome::InitBarriers() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Barriere.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY;
			if (lineStream >> rotX >> rotY) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmBarrier(),
						PxVec3(0.75f, 4.0f, 10.0f),
						PxQuat(rotX, rotY, 0.0f, 1.0f),
						0.5f,
						+2.0f,
						STypeObject::eHardObject,
						true,
						false
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();

		OBJLoader loaderBarrier1;
		OBJLoader loaderBarrier2;

		loaderBarrier1.Load(LoadParams{ "BiomeChaud_Barriere1.obj", DataPath("Models/BiomeChaud/Reliefs/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderBarrier1, "BiomeChaud_Barriere1.obj", DataPath("Models/BiomeChaud/Reliefs/"), 2.0f, STypeObject::eHardObject, false, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, 1));

		loaderBarrier2.Load(LoadParams{ "BiomeChaud_Barriere2.obj", DataPath("Models/BiomeChaud/Reliefs/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderBarrier2, "BiomeChaud_Barriere2.obj", DataPath("Models/BiomeChaud/Reliefs/"), 2.0f, STypeObject::eHardObject, false, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, 1));
	}

	void WarmBiome::InitHaybales() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Ballot.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;

			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmBale(),
						PxVec3(2.0f, 2.0f, 3.85f),
						PxQuat(rotX, rotY, 0.0f, 1.0f),
						0.5f,
						1.5f,
						STypeObject::eHayBale,
						true,
						true
					);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void WarmBiome::InitFlags() {
		OBJLoader loaderFlagFrance1;
		loaderFlagFrance1.Load(LoadParams{ "BiomeChaud_DrapeauFrance1.obj", DataPath("Models/BiomeChaud/Props/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loaderFlagFrance1, "BiomeChaud_DrapeauFrance1.obj", DataPath("Models/BiomeChaud/Props/"), 0.3f, STypeObject::eHardObject, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		OBJLoader loaderFlagFrance2;
		loaderFlagFrance2.Load(LoadParams{ "BiomeChaud_DrapeauFrance2.obj", DataPath("Models/BiomeChaud/Props/") });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(loaderFlagFrance2, "BiomeChaud_DrapeauFrance2.obj", DataPath("Models/BiomeChaud/Props/"), 0.3f, STypeObject::eHardObject, true, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::InitPlots() {
		OBJLoader loader;
		loader.Load(LoadParams{ "BiomeChaud_Plots.obj", DataPath("Models/BiomeChaud/Props/") });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(loader, "BiomeChaud_Plots.obj", DataPath("Models/BiomeChaud/Props/"), 0.2f, STypeObject::eHardObject, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, 3));
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
	// ==================================================================================================================================================== //

	void WarmBiome::InitCows() {
		std::ifstream file(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Cow.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY;

			if (lineStream >> rotX >> rotY) {
				CreateCow(PxQuat(rotX, rotY, 0.0f, 1.0f));
			}
		}
		file.close();
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES TRIGGERS =========================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::InitTriggChangeBiome() {
		PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);

		if (pPhysXtriggChangBiome != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggChangBiome));
		}
	}

	void WarmBiome::InitTriggGoalCow() {
		PxRigidStatic* pPhysXtrigg = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_GOAL_COW, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerGoalCow);

		if (pPhysXtrigg != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtrigg);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtrigg));
		}
	}

	void WarmBiome::InitTriggTunnel() {
		PxRigidStatic* pPhysXtriggTunnel1 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_WARM_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerEntryTunnel);

		if (pPhysXtriggTunnel1 != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel1);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggTunnel1));
		}

		PxRigidStatic* pPhysXtriggTunnel2 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_WARM_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerExitTunnel);

		if (pPhysXtriggTunnel2 != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel2);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggTunnel2));
		}
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CREATION ===================================================================== //
	// ==================================================================================================================================================== //

	// ============================= MAISON ============================= //

	void WarmBiome::CreateHouse(PxQuat quat) {

		const int nbRandom = std::rand() % 2;
		const PxVec3 size;
		OBJLoader loader;

		if (nbRandom == 0)	{ CreateHouse1(quat); }
		else				{ CreateHouse2(quat); }
	}

	void WarmBiome::CreateHouse1(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmHouse(),
				HITBOX_SIZE_HOUSE_1,
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				DIFF_RADIUS_HOUSE_1,
				STypeObject::eHardObject,
				true,
				true
			);
		colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
	}

	void WarmBiome::CreateHouse2(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmHouse2(),
				HITBOX_SIZE_HOUSE_2,
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				DIFF_RADIUS_HOUSE_2,
				STypeObject::eHardObject,
				true,
				true
			);
		colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
	}

	// ============================= STORE ============================= //

	void WarmBiome::CreateStore(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*OBJLoaderManager::GetInstance().GetLoaderBiomeWarmStore(),
				PxVec3(9.0f, 4.0f, 7.0f),
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				-0.7f,
				STypeObject::eHardObject,
				true,
				true
			);
		colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
	}

	// ============================= ARBRE ============================= //

	void WarmBiome::CreateTree(PxQuat quat, std::pair <int, int> pair) {
		const int nbRandom = std::rand() % 2;
		OBJLoader loader;

		loader = (nbRandom == 0
			? *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmTree1()
			: *OBJLoaderManager::GetInstance().GetOBJLoaderBiomeWarmTree2());

		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				loader,
				PxVec3(1.1f, 4.0f, 1.1f),
				PxQuat(quat.x, quat.y, quat.z, quat.w),
				0.5f,
				-1.0f,
				STypeObject::eHardObject,
				true,
				true
			);
		colliders.emplace_back(std::move(pGameObject), pair);
	}

	// ============================= VACHE ============================= //

	void WarmBiome::CreateCow(PxQuat quat) {

		const PxVec3 centerToPosCow = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionCow = centerToPosCow * (RADIUS_PLANET + DIFF_RADIUS_COW);
		const PxQuat rotationCow = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosCow);

		animals.push_back(std::make_unique<Cow>(PxTransform(positionCow, rotationCow), true));
	}

	// ==================================================================================================================================================== //
	// =================================================================== REPLACEMENT ==================================================================== //
	// ==================================================================================================================================================== //

	void WarmBiome::ReplaceCows() {
		std::vector<DynamicMeshObject*> cows = GetCows();

		std::ifstream file(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Cow.txt"));
		if (!file.is_open()) { return; }

		std::string line;
		unsigned int idx = 0;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY;

			if (lineStream >> rotX >> rotY) {

				const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(PxQuat(rotX, rotY, 0.0f, 1.0f));
				const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + DIFF_RADIUS_COW);
				const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

				const PxTransform transform(positionOBJ, rotation);
				cows[idx]->GetRigidDynamic()->setGlobalPose(transform);

				PxRigidDynamic* dynamicActor = cows[idx]->GetRigidDynamic()->is<PxRigidDynamic>();

				if (dynamicActor) {
					dynamicActor->setLinearVelocity(PxVec3(0.0f, 0.0f, 0.0f));
					dynamicActor->setAngularVelocity(PxVec3(0.0f, 0.0f, 0.0f));
				}
			}
			++idx;
		}
		file.close();
	}

	void WarmBiome::ReplaceBonusMalus() {
		EraseAllBoosts();
		InitBoosts(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_Bonus.txt"), STypeObject::eTriggerSuperBoost, true);

		AddMysteriesBox(DataPath("Models/BlenderData/BiomeChaud/BiomeChaud_MysteriesBox.txt"), true);
		nbMysterieBoxTaken = 0;
	}
} // namespace RocketRace
