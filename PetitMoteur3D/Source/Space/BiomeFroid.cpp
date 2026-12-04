#include "stdafx.h"
#include "Space/BiomeFroid.h"

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/TypeObject.h"
#include "MeshObject/ObjetMesh.h"
#include "PhysX/PhysXManager.h"
#include "Ressource/ChargeurOBJ.h"
#include "Ressource/ChargeurOBJManager.h"
#include "Ressource/CreationWithBlender.h"
#include "Space/Animaux/Penguin.h"
#include "Space/Animaux/PolarBear.h"
#include "Utils/Constantes.h"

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

namespace PM3D
{
	// ==================================================================================================================================================== //
	// ====================================================================== GETTERS ===================================================================== //
	// ==================================================================================================================================================== //
	std::vector <DynamicMeshObject*> BiomeFroid::GetPenguins() {
		std::vector <DynamicMeshObject*> penguins;
		for (auto& animal : animals) {
			if (auto* penguin = dynamic_cast<Penguin*>(animal.get())) {
				penguins.push_back(penguin);
			}
		}
		return penguins;
	}

	std::vector <DynamicMeshObject*> BiomeFroid::GetPolarBears() {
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

	void BiomeFroid::Init() {
		InitReliefs();				// Initialisation des reliefs
		InitMoon();
		InitDeathZones();			// Initialisation des zones amenant la mort du joueur (lac et lave)
		InitIcyTerrain();
		InitBuildings();			// Initialisation des batîments
		InitProps();				// Initialisation des objets "accessoires" : arbres, ballots de pailles ...
		InitAnimals();				// Initialisation des animaux
		InitTriggers();				// Initialisation des triggers
	}

	void BiomeFroid::ReplaceAnimals() {
		ReplacePenguins();
		ReplacePolarBears();
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATIONS GÉNÉRALES ============================================================ //
	// ==================================================================================================================================================== //
	void BiomeFroid::InitReliefs() {
		InitMountains();
		InitRocks();
		InitJump();
		InitExitWall();
	}

	void BiomeFroid::InitMoon() {
		ChargeurOBJ chargeurMoon;

		chargeurMoon.Chargement(ParametresChargement{ "moon.obj", ".\\Modeles\\Global\\" });
		std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeurMoon);
		pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
		backSets.push_back(std::make_unique<DirectXMeshObject>(std::move(pDirectXOBJ)));
	}

	void BiomeFroid::InitDeathZones() {
		PxRigidStatic* pLacRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_GrosTrouCollider.obj", ".\\Modeles\\BiomeFroid\\Lac\\", 0.0f, false, STypeObject::eDeadZone);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pLacRigidStatic));

		PxRigidStatic* pPetitLacRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_PetitTrouCollider.obj", ".\\Modeles\\BiomeFroid\\Lac\\", 0.0f, false, STypeObject::eDeadZone);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPetitLacRigidStatic));

		PxRigidStatic* pMiniLacRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_MiniTrouCollider.obj", ".\\Modeles\\BiomeFroid\\Lac\\", 0.0f, false, STypeObject::eDeadZone);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pMiniLacRigidStatic));
	}

	void BiomeFroid::InitIcyTerrain() {
		PxRigidStatic* pLacRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_LacGlace.obj", ".\\Modeles\\BiomeFroid\\Lac\\", 0.0f, false, STypeObject::eIceIn);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pLacRigidStatic));

		PxRigidStatic* pLacBordureRigidStatic = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_LacGlaceBordure.obj", ".\\Modeles\\BiomeFroid\\Lac\\", 0.0f, false, STypeObject::eIceOut);
		invTriggers.push_back(std::make_unique<PhysXStaticObject>(pLacBordureRigidStatic));
	}

	void BiomeFroid::InitBuildings() {
		InitHouses();
		InitIgloos();
		InitCastle();
		InitWalls();
	}

	void BiomeFroid::InitProps() {
		InitForest();
		InitTrees();
		InitArbresNoel();
		InitGifts();
		InitSnowman();

		//=== Barrieres ===//
		InitBarrieres("Modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_RocheBarriere.txt", END_TURN_ROCHE);
		InitBarrieres("Modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_AvalancheBarriere.txt", END_TURN_AVALANCHE);
		//=== Petit cônes ===//
		InitPetitsCones("Modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_RochePetitCone.txt", END_TURN_ROCHE);
		InitPetitsCones("Modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_AvalanchePetitCone.txt", END_TURN_AVALANCHE);
		//=== Grands cônes ===//
		InitGrandsCones("Modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_RocheGrandCone.txt", END_TURN_ROCHE);
		InitGrandsCones("Modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_AvalancheGrandCone.txt", END_TURN_AVALANCHE);

		ChargeurOBJ chargeurSnowmanSki1;
		chargeurSnowmanSki1.Chargement(ParametresChargement{ "BiomeFroid_SnowmanSki1.obj", ".\\Modeles\\BiomeFroid\\Props\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurSnowmanSki1, "BiomeFroid_SnowmanSki1.obj", ".\\Modeles\\BiomeFroid\\Props\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurSnowmanSki2;
		chargeurSnowmanSki2.Chargement(ParametresChargement{ "BiomeFroid_SnowmanSki2.obj", ".\\Modeles\\BiomeFroid\\Props\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurSnowmanSki2, "BiomeFroid_SnowmanSki2.obj", ".\\Modeles\\BiomeFroid\\Props\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurPilarSki1;
		chargeurPilarSki1.Chargement(ParametresChargement{ "BiomeFroid_PilarSki1.obj", ".\\Modeles\\BiomeFroid\\Props\\" });
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurPilarSki1, "BiomeFroid_PilarSki1.obj", ".\\Modeles\\BiomeFroid\\Props\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurPilarSki2;
		chargeurPilarSki2.Chargement(ParametresChargement{ "BiomeFroid_PilarSki2.obj", ".\\Modeles\\BiomeFroid\\Props\\" });
		auto pGameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurPilarSki2, "BiomeFroid_PilarSki2.obj", ".\\Modeles\\BiomeFroid\\Props\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject4), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurPingouinPeche;
		chargeurPingouinPeche.Chargement(ParametresChargement{ "BiomeFroid_PenguinPeche.obj", ".\\Modeles\\BiomeFroid\\Animaux\\" });
		auto pGameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurPingouinPeche, "BiomeFroid_PenguinPeche.obj", ".\\Modeles\\BiomeFroid\\Animaux\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject5), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurWalrus;
		chargeurWalrus.Chargement(ParametresChargement{ "BiomeFroid_Walrus.obj", ".\\Modeles\\BiomeFroid\\Props\\" });
		auto pGameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurWalrus, "BiomeFroid_Walrus.obj", ".\\Modeles\\BiomeFroid\\Props\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject6), std::pair<int, int>(1, INT_MAX));

		InitFlags();
	}

	void BiomeFroid::InitAnimals() {
		InitPenguins();
		InitBears();
	}

	void BiomeFroid::InitBoostsMysteries() {
		EraseAllBoostsMysteries();
		InitBoosts("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Bolt.txt", STypeObject::eTriggerSuperSuperBoost, false);
		InitMysteriesBox("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Malus.txt", false);
		nbMysterieBoxTaken = 0;

	}

	void BiomeFroid::InitTriggers() {
		InitTriggChangementBiome();
		InitBoostsMysteries();
		InitTriggTunnel();
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES RELIEFS ============================================================ //
	// ==================================================================================================================================================== //

	void BiomeFroid::InitMountains() {
		ChargeurOBJ chargeurMontagne1;
		ChargeurOBJ chargeurMontagne2;
		ChargeurOBJ chargeurMontagne3;

		chargeurMontagne1.Chargement(ParametresChargement{ "BiomeFroid_Montagne1.obj", ".\\Modeles\\BiomeFroid\\Montagnes\\"});
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMontagne1, "BiomeFroid_Montagne1.obj", ".\\Modeles\\BiomeFroid\\Montagnes\\", 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		chargeurMontagne2.Chargement(ParametresChargement{ "BiomeFroid_Montagne2.obj", ".\\Modeles\\BiomeFroid\\Montagnes\\"});
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMontagne2, "BiomeFroid_Montagne2.obj", ".\\Modeles\\BiomeFroid\\Montagnes\\", 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		chargeurMontagne3.Chargement(ParametresChargement{ "BiomeFroid_Montagne3.obj", ".\\Modeles\\BiomeFroid\\Montagnes\\"});
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMontagne3, "BiomeFroid_Montagne3.obj", ".\\Modeles\\BiomeFroid\\Montagnes\\", 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));
	}

	void BiomeFroid::InitRocks() {
		ChargeurOBJ chargeurRoche1;
		ChargeurOBJ chargeurRoche2;

		chargeurRoche1.Chargement(ParametresChargement{ "BiomeFroid_BigRock.obj", ".\\Modeles\\BiomeFroid\\Roches\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurRoche1, "BiomeFroid_BigRock.obj", ".\\Modeles\\BiomeFroid\\Roches\\", 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, END_TURN_ROCHE));

		chargeurRoche2.Chargement(ParametresChargement{ "BiomeFroid_Avalanche.obj", ".\\Modeles\\BiomeFroid\\Roches\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurRoche2, "BiomeFroid_Avalanche.obj", ".\\Modeles\\BiomeFroid\\Roches\\", 0.3f, STypeObject::eRelief, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, END_TURN_AVALANCHE));
	}

	void BiomeFroid::InitJump() {
		ChargeurOBJ chargeurJump;
		chargeurJump.Chargement(ParametresChargement{ "BiomeFroid_Saut2.obj", ".\\Modeles\\BiomeFroid\\Props\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurJump, "BiomeFroid_Saut.obj", ".\\Modeles\\BiomeFroid\\Props\\", 0.0f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void BiomeFroid::InitExitWall() {
		ChargeurOBJ chargeurExitWall;

		chargeurExitWall.Chargement(ParametresChargement{ "BiomeFroid_ExitWall.obj", ".\\Modeles\\BiomeFroid\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurExitWall, "BiomeFroid_ExitWall.obj", ".\\Modeles\\BiomeFroid\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
	// ==================================================================================================================================================== //
	void BiomeFroid::InitHouses() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_House.txt");

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				ChargeurOBJ chargeur;
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdHouse();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						chargeur,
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

		ChargeurOBJ chargeurHouse1;
		chargeurHouse1.Chargement(ParametresChargement{ "BiomeFroid_House1.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurHouse1, "BiomeFroid_House1_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurHouse2;
		chargeurHouse2.Chargement(ParametresChargement{ "BiomeFroid_House2.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurHouse2, "BiomeFroid_House2_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurHouse3;
		chargeurHouse3.Chargement(ParametresChargement{ "BiomeFroid_House3.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurHouse3, "BiomeFroid_House3_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurHouse4;
		chargeurHouse4.Chargement(ParametresChargement{ "BiomeFroid_House4.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurHouse4, "BiomeFroid_House4_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject4), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurHouse5;
		chargeurHouse5.Chargement(ParametresChargement{ "BiomeFroid_House5.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurHouse5, "BiomeFroid_House5_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject5), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurMoulin;
		chargeurMoulin.Chargement(ParametresChargement{ "BiomeFroid_Moulin.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMoulin, "BiomeFroid_Moulin_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject6), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurChurch;
		chargeurChurch.Chargement(ParametresChargement{ "BiomeFroid_Church.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject7 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurChurch, "BiomeFroid_Church_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject7), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurPuit1;
		chargeurPuit1.Chargement(ParametresChargement{ "BiomeFroid_Puit1.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject8 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurPuit1, "BiomeFroid_Puit1_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject8), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeurPuit2;
		chargeurPuit2.Chargement(ParametresChargement{ "BiomeFroid_Puit2.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject9 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurPuit2, "BiomeFroid_Puit2_Collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject9), std::pair<int, int>(1, INT_MAX));

	}

	void BiomeFroid::InitIgloos() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Igloo.txt");

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				ChargeurOBJ chargeur;
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdIgloo();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						chargeur,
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

	void BiomeFroid::InitCastle() {
		ChargeurOBJ chargeurChateau;
		chargeurChateau.Chargement(ParametresChargement{ "BiomeFroid_Chateau.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurChateau, "BiomeFroid_Chateau_collider.obj", ".\\Modeles\\BiomeFroid\\Maison\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void BiomeFroid::InitWalls() {
		InitWall1();
		InitWall2();
		InitWall3();
		InitWall4();
		InitWall5();
		InitTower1();
		InitTower2();
		InitTower3();
	}

	void BiomeFroid::InitWall1() {
		ChargeurOBJ chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdMur1();
		std::ifstream file(".\\Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Mur1.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(chargeur, "BiomeFroid_Mur1Collider.obj", ".\\Modeles\\BiomeFroid\\Murs\\", quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void BiomeFroid::InitWall2() {
		ChargeurOBJ chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdMur2();
		std::ifstream file(".\\Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Mur2.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(chargeur, "BiomeFroid_Mur2Collider.obj", ".\\Modeles\\BiomeFroid\\Murs\\", quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void BiomeFroid::InitWall3() {
		ChargeurOBJ chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdMur3();
		std::ifstream file(".\\Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Mur3.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(chargeur, "BiomeFroid_Mur3Collider.obj", ".\\Modeles\\BiomeFroid\\Murs\\", quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void BiomeFroid::InitWall4() {
		ChargeurOBJ chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdMur4();
		std::ifstream file(".\\Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Mur4.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(chargeur, "BiomeFroid_Mur4Collider.obj", ".\\Modeles\\BiomeFroid\\Murs\\", quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void BiomeFroid::InitWall5() {
		ChargeurOBJ chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdMur5();
		std::ifstream file(".\\Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Mur5.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(chargeur, "BiomeFroid_Mur5Collider.obj", ".\\Modeles\\BiomeFroid\\Murs\\", quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void BiomeFroid::InitTower1() {
		ChargeurOBJ chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdTour1();
		std::ifstream file(".\\Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Tour1.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(chargeur, "BiomeFroid_Tour1Collider.obj", ".\\Modeles\\BiomeFroid\\Murs\\", quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void BiomeFroid::InitTower2() {
		ChargeurOBJ chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdTour2();
		std::ifstream file(".\\Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Tour2.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(chargeur, "BiomeFroid_Tour2Collider.obj", ".\\Modeles\\BiomeFroid\\Murs\\", quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	void BiomeFroid::InitTower3() {
		ChargeurOBJ chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdTour3();
		std::ifstream file(".\\Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Tour3.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;
			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				const PxQuat quat = PxQuat(rotX, rotY, rotZ, rotW);
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersCookedWithQuat(chargeur, "BiomeFroid_Tour3Collider.obj", ".\\Modeles\\BiomeFroid\\Murs\\", quat, -0.3f, STypeObject::eHardObject, false);
				colliders.emplace_back(std::move(pGameObject), std::pair<int, int>(1, INT_MAX));
			}
		}
		file.close();
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATION DES PROPS ============================================================= //
	// ==================================================================================================================================================== //

	void BiomeFroid::InitForest() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Sapin.txt");

		if (!file.is_open()) {
			return;
		}

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				std::vector<ChargeurOBJ*> vecArbres = ChargeurOBJManager::GetInstance().GetChargeursForet();
				const int nbRandom = std::rand() % vecArbres.size();
				ChargeurOBJ chargeur = *vecArbres[nbRandom];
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
						chargeur,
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

	void BiomeFroid::InitTrees() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Rowtree.txt");

		if (!file.is_open()) {
			return;
		}

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				std::vector<ChargeurOBJ*> vecArbres = ChargeurOBJManager::GetInstance().GetChargeursArbres();
				const int nbRandom = std::rand() % vecArbres.size();
				ChargeurOBJ chargeur = *vecArbres[nbRandom];

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						chargeur,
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

	void BiomeFroid::InitArbresNoel() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_ArbreNoel.txt");

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				ChargeurOBJ chargeur;
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurBiomeColdArbreNoel();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						chargeur,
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

	void BiomeFroid::InitGifts() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Gift.txt");

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				ChargeurOBJ chargeur;
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdGift();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						chargeur,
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

	void BiomeFroid::InitSnowman() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Snowman.txt");

		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {
				ChargeurOBJ chargeur;
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdSnowman();

				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						chargeur,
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

	void BiomeFroid::InitBarrieres(std::string filePath, std::string fileName, int endTurn) {
		std::ifstream file(filePath + fileName);
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;
			if (lineStream >> rotX >> rotY >> rotZ) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdBarriere(),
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

	void BiomeFroid::InitPetitsCones(std::string filePath, std::string fileName, int endTurn) {
		std::ifstream file(filePath+fileName);
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;
			if (lineStream >> rotX >> rotY >> rotZ) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdPetitCone(),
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

	void BiomeFroid::InitGrandsCones(std::string filePath, std::string fileName, int endTurn) {
		std::ifstream file(filePath + fileName);
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;
			if (lineStream >> rotX >> rotY >> rotZ) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdGrandCone(),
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

	void BiomeFroid::InitFlags() {
		ChargeurOBJ chargeuDrapeauQuebec1;
		chargeuDrapeauQuebec1.Chargement(ParametresChargement{ "BiomeFroid_DrapeauQuebec1.obj", ".\\Modeles\\BiomeFroid\\Drapeau\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeuDrapeauQuebec1, "BiomeFroid_DrapeauQuebec1.obj", ".\\Modeles\\BiomeFroid\\Drapeau\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeuDrapeauQuebec2;
		chargeuDrapeauQuebec2.Chargement(ParametresChargement{ "BiomeFroid_DrapeauQuebec2.obj", ".\\Modeles\\BiomeFroid\\Drapeau\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeuDrapeauQuebec2, "BiomeFroid_DrapeauQuebec2.obj", ".\\Modeles\\BiomeFroid\\Drapeau\\", 0.3f, STypeObject::eHardObject, true, false);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
	// ==================================================================================================================================================== //

	void BiomeFroid::InitPenguins() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Penguin.txt");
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

	void BiomeFroid::InitBears() {
		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_PolarBear.txt");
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

	void BiomeFroid::InitTriggChangementBiome() {
		PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);

		if (pPhysXtriggChangBiome != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggChangBiome));
		}
	}

	void BiomeFroid::InitTriggTunnel() {
		//***
		PxRigidStatic* pPhysXtriggTunnel1 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_FROID_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerEntryTunnel);

		if (pPhysXtriggTunnel1 != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel1);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggTunnel1));
		}

		PxRigidStatic* pPhysXtriggTunnel2 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_FROID_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerExitTunnel);

		if (pPhysXtriggTunnel2 != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel2);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggTunnel2));
		}
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CREATION ===================================================================== //
	// ==================================================================================================================================================== //

	// ============================= MAISON ============================= //

	void BiomeFroid::CreateHouse(PxQuat quat) {

		const int nbRandom = std::rand() % 2;

		if (nbRandom == 0) { CreateHouse1(quat); }
		else { CreateHouse2(quat); }
	}

	void BiomeFroid::CreateHouse1(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdHouse(),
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

	void BiomeFroid::CreateHouse2(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdHouse(),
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
	void BiomeFroid::CreatePenguin(PxQuat quat) {
		const PxVec3 centerToPosPenguin = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionPenguin = centerToPosPenguin * (RADIUS_PLANET + DIFF_RADIUS_PENGUIN);
		const PxQuat rotationPenguin = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosPenguin);

		const bool withHat = std::rand() % 2 == 1;
		animals.push_back(std::make_unique<Penguin>(PxTransform(positionPenguin, rotationPenguin), false, withHat));
	}

	void BiomeFroid::CreateBear(PxQuat quat) {
		const PxVec3 centerToPosBear = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionBear = centerToPosBear * (RADIUS_PLANET + DIFF_RADIUS_POLARBEAR);
		const PxQuat rotationBear = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosBear);

		animals.push_back(std::make_unique<PolarBear>(PxTransform(positionBear, rotationBear), false));
	}

	// ==================================================================================================================================================== //
	// =================================================================== REPLACEMENT ==================================================================== //
	// ==================================================================================================================================================== //

	void BiomeFroid::ReplacePenguins() {
		std::vector<DynamicMeshObject*> penguins = GetPenguins();

		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Penguin.txt");
		if (!file.is_open()) { return; }

		std::string line;
		unsigned int indice = 0;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {

				const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(PxQuat(rotX, rotY, rotZ, 1.0f));
				const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + DIFF_RADIUS_PENGUIN);
				const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

				const PxTransform transform(positionOBJ, rotation);
				penguins[indice]->GetRigidDynamic()->setGlobalPose(transform);

				PxRigidDynamic* dynamicActor = penguins[indice]->GetRigidDynamic()->is<PxRigidDynamic>();

				if (dynamicActor) {
					dynamicActor->setLinearVelocity(PxVec3(0.0f, 0.0f, 0.0f));
					dynamicActor->setAngularVelocity(PxVec3(0.0f, 0.0f, 0.0f));
				}
			}
			++indice;
		}
		file.close();
	}

	void BiomeFroid::ReplacePolarBears() {
		std::vector<DynamicMeshObject*> bears = GetPolarBears();

		std::ifstream file("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_PolarBear.txt");
		if (!file.is_open()) { return; }

		std::string line;
		unsigned int indice = 0;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ;

			if (lineStream >> rotX >> rotY >> rotZ) {

				const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(PxQuat(rotX, rotY, rotZ, 1.0f));
				const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + DIFF_RADIUS_PENGUIN);
				const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

				const PxTransform transform(positionOBJ, rotation);
				bears[indice]->GetRigidDynamic()->setGlobalPose(transform);

				PxRigidDynamic* dynamicActor = bears[indice]->GetRigidDynamic()->is<PxRigidDynamic>();

				if (dynamicActor) {
					dynamicActor->setLinearVelocity(PxVec3(0.0f, 0.0f, 0.0f));
					dynamicActor->setAngularVelocity(PxVec3(0.0f, 0.0f, 0.0f));
				}
			}
			++indice;
		}
		file.close();
	}

	void BiomeFroid::ReplaceBonusMalus() {
		EraseAllBoosts();
		InitBoosts("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Bolt.txt", STypeObject::eTriggerSuperSuperBoost, false);

		AddMysteriesBox("Modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Malus.txt", false);
		nbMysterieBoxTaken = 0;
	}
} // namespace PM3D
