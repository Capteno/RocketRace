#include "stdafx.h"
#include "Space/BiomeChaud.h"

#include "GameObject/DynamicMeshObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/TypeObject.h"
#include "PhysX/PhysXManager.h"
#include "Ressource/ChargeurOBJ.h"
#include "Ressource/ChargeurOBJManager.h"
#include "Ressource/CreationWithBlender.h"
#include "Space/Animaux/Vache.h"
#include "Utils/Constantes.h"

#include <PxPhysicsAPI.h>

#include <climits>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace physx;

namespace PM3D
{
	// ==================================================================================================================================================== //
	// ====================================================================== GETTERS ===================================================================== //
	// ==================================================================================================================================================== //

	std::vector <DynamicMeshObject*> BiomeChaud::GetCows() {
		std::vector <DynamicMeshObject*> cows;
		for (auto& animal : animals) {
			if (auto* cow = dynamic_cast<Vache*>(animal.get())) {
				cows.push_back(cow);
			}
		}
		return cows;
	}

	// ==================================================================================================================================================== //
	// ==================================================================== OVERRIDE ====================================================================== //
	// ==================================================================================================================================================== //

	void BiomeChaud::Init() {

		InitReliefs();				// Initialisation des reliefs
		InitDeathZones();			// Initialisation des zones amenant la mort du joueur (lac et lave)
		InitBuildings();			// Initialisation des batîments
		InitProps();				// Initialisation des objets "accessoires" : arbres, ballots de pailles ...
		InitAnimals();				// Initialisation des animaux
		InitTriggers();				// Initialisation des triggers
	}

	void BiomeChaud::ReplaceAnimals() {
		ReplaceCows();
	}

	// ==================================================================================================================================================== //
	// ============================================================= INITIALISATIONS GÉNÉRALES ============================================================ //
	// ==================================================================================================================================================== //

	void BiomeChaud::InitReliefs() {
		InitMountains();
		InitMountainsArches();
		InitBridges();
		InitJumps();
		InitExitWall();
	}

	void BiomeChaud::InitDeathZones() {
		InitLava();
		InitWaterZones();
	}

	void BiomeChaud::InitBuildings() {
		InitHouses();
		InitStores();
	}

	void BiomeChaud::InitProps() {
		InitTrees();
		InitBarriers();
		InitHaybales();
		InitFlags();
		//InitPlots();
	}

	void BiomeChaud::InitAnimals() {
		InitCows();
	}

	void BiomeChaud::InitBoostsMysteries() {
		EraseAllBoostsMysteries();
		InitBoosts("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Bonus.txt", STypeObject::eTriggerSuperBoost, true);
		InitMysteriesBox("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_MysteriesBox.txt", true);
		nbMysterieBoxTaken = 0;
	}

	void BiomeChaud::InitTriggers() {
		InitTriggChangementBiome();
		InitBoostsMysteries();
		InitTriggGoalVache();
		InitTriggTunnel();
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES RELIEFS ============================================================ //
	// ==================================================================================================================================================== //

	void BiomeChaud::InitMountains() {
		ChargeurOBJ chargeurMontagne1;
		ChargeurOBJ chargeurMontagne2;
		ChargeurOBJ chargeurMontagne3;
		ChargeurOBJ chargeurMontagne4;
		ChargeurOBJ chargeurMontagne5;

		chargeurMontagne1.Chargement(ParametresChargement{ "BiomeChaud_Montagne1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMontagne1, "BiomeChaud_Montagne1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		chargeurMontagne2.Chargement(ParametresChargement{ "BiomeChaud_Montagne2.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMontagne2, "BiomeChaud_Montagne2.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		chargeurMontagne3.Chargement(ParametresChargement{ "BiomeChaud_Montagne3.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMontagne3, "BiomeChaud_Montagne3.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));

		chargeurMontagne4.Chargement(ParametresChargement{ "BiomeChaud_Montagne4.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
		auto pGameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMontagne4, "BiomeChaud_Montagne4.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject4), std::pair<int, int>(1, INT_MAX));

		chargeurMontagne5.Chargement(ParametresChargement{ "BiomeChaud_Montagne5.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
		auto pGameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurMontagne5, "BiomeChaud_Montagne5.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Montagnes\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject5), std::pair<int, int>(1, INT_MAX));
	}

	void BiomeChaud::InitMountainsArches() {
		ChargeurOBJ chargeurArche1;
		ChargeurOBJ chargeurArche2;

		chargeurArche1.Chargement(ParametresChargement{ "BiomeChaud_Arche1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Arches\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurArche1, "BiomeChaud_Arche1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Arches\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		chargeurArche2.Chargement(ParametresChargement{ "BiomeChaud_Arche2.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Arches\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurArche2, "BiomeChaud_Arche2.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Arches\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void BiomeChaud::InitBridges() {
		ChargeurOBJ chargeurPont1;
		ChargeurOBJ chargeurPont2;

		chargeurPont1.Chargement(ParametresChargement{ "BiomeChaud_Pont1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Ponts\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurPont1, "BiomeChaud_Pont1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Ponts\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		chargeurPont2.Chargement(ParametresChargement{ "BiomeChaud_Pont2.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Ponts\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurPont2, "BiomeChaud_Pont2.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Ponts\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void BiomeChaud::InitJumps() {
		ChargeurOBJ chargeurSaut1;

		chargeurSaut1.Chargement(ParametresChargement{ "BiomeChaud_Saut1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Jumps\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurSaut1, "BiomeChaud_Saut1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\Jumps\\", 0.3f, STypeObject::eRelief, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	void BiomeChaud::InitExitWall() {
		ChargeurOBJ chargeurExitWall;
		chargeurExitWall.Chargement(ParametresChargement{ "BiomeChaud_ExitWall.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurExitWall, "BiomeChaud_ExitWall.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\", 0.3f, STypeObject::eHardObject, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
	// ==================================================================================================================================================== //

	void BiomeChaud::InitLava() {
		ChargeurOBJ chargeurLave;
		chargeurLave.Chargement(ParametresChargement{ "BiomeChaud_Lave.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Lave\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurLave, "BiomeChaud_Lave.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Lave\\", 4.3f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(3, INT_MAX));
	}

	void BiomeChaud::InitWaterZones() {
		ChargeurOBJ chargeurLac1;
		ChargeurOBJ chargeurLac2;
		ChargeurOBJ chargeurRiviere11;
		ChargeurOBJ chargeurRiviere12;
		ChargeurOBJ chargeurRiviere21;
		ChargeurOBJ chargeurRiviere22;

		chargeurLac1.Chargement(ParametresChargement{ "BiomeChaud_Lac1.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Lac\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurLac1, "BiomeChaud_Lac1.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Lac\\", 0.0f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		chargeurLac2.Chargement(ParametresChargement{ "BiomeChaud_Lac2.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Lac\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurLac2, "BiomeChaud_Lac2.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Lac\\", 0.0f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));

		chargeurRiviere11.Chargement(ParametresChargement{ "BiomeChaud_Riviere1-1.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Riviere\\" });
		auto pGameObject3 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurRiviere11, "BiomeChaud_Riviere1-1.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Riviere\\", 0.3f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject3), std::pair<int, int>(1, INT_MAX));

		chargeurRiviere12.Chargement(ParametresChargement{ "BiomeChaud_Riviere1-2.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Riviere\\" });
		auto pGameObject4 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurRiviere12, "BiomeChaud_Riviere1-2.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Riviere\\", 0.3f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject4), std::pair<int, int>(1, INT_MAX));

		chargeurRiviere21.Chargement(ParametresChargement{ "BiomeChaud_Riviere2-1.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Riviere\\" });
		auto pGameObject5 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurRiviere21, "BiomeChaud_Riviere2-1.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Riviere\\", 1.5f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject5), std::pair<int, int>(1, INT_MAX));

		chargeurRiviere22.Chargement(ParametresChargement{ "BiomeChaud_Riviere2-2.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Riviere\\" });
		auto pGameObject6 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurRiviere21, "BiomeChaud_Riviere2-2.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Riviere\\", 1.5f, STypeObject::eDeadZone, false, true);
		colliders.emplace_back(std::move(pGameObject6), std::pair<int, int>(1, INT_MAX));
	}

	// ==================================================================================================================================================== //
	// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
	// ==================================================================================================================================================== //

	void BiomeChaud::InitHouses() {
		std::ifstream file("Modeles\\BlenderData\\BiomeChaud\\Biomechaud_Maison.txt");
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

	void BiomeChaud::InitStores() {
		std::ifstream file("Modeles\\BlenderData\\BiomeChaud\\Biomechaud_Store.txt");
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

	void BiomeChaud::InitTrees() {
		std::ifstream file("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Arbre.txt");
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

		std::ifstream fileTemp("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_ArbreTemp.txt");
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

	void BiomeChaud::InitBarriers() {
		std::ifstream file("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Barriere.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY;
			if (lineStream >> rotX >> rotY) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmBarriere(),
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

		ChargeurOBJ chargeurBarriere1;
		ChargeurOBJ chargeurBarriere2;

		chargeurBarriere1.Chargement(ParametresChargement{ "BiomeChaud_Barriere1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurBarriere1, "BiomeChaud_Barriere1.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\", 2.0f, STypeObject::eHardObject, false, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, 1));

		chargeurBarriere2.Chargement(ParametresChargement{ "BiomeChaud_Barriere2.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeurBarriere2, "BiomeChaud_Barriere2.obj", ".\\Modeles\\BiomeChaud\\Reliefs\\", 2.0f, STypeObject::eHardObject, false, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, 1));
	}

	void BiomeChaud::InitHaybales() {
		std::ifstream file("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Ballot.txt");
		if (!file.is_open()) { return; }

		std::string line;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY, rotZ, rotW;

			if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
				auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
						*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmBallot(),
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

	void BiomeChaud::InitFlags() {
		ChargeurOBJ chargeuDrapeauFrance1;
		chargeuDrapeauFrance1.Chargement(ParametresChargement{ "BiomeChaud_DrapeauFrance1.obj", ".\\Modeles\\BiomeChaud\\Props\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeuDrapeauFrance1, "BiomeChaud_DrapeauFrance1.obj", ".\\Modeles\\BiomeChaud\\Props\\", 0.3f, STypeObject::eHardObject, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, INT_MAX));

		ChargeurOBJ chargeuDrapeauFrance2;
		chargeuDrapeauFrance2.Chargement(ParametresChargement{ "BiomeChaud_DrapeauFrance2.obj", ".\\Modeles\\BiomeChaud\\Props\\" });
		auto pGameObject2 = CreationWithBlender::CreateBiomeCollidersCooked(chargeuDrapeauFrance2, "BiomeChaud_DrapeauFrance2.obj", ".\\Modeles\\BiomeChaud\\Props\\", 0.3f, STypeObject::eHardObject, true, true);
		colliders.emplace_back(std::move(pGameObject2), std::pair<int, int>(1, INT_MAX));
	}

	void BiomeChaud::InitPlots() {
		ChargeurOBJ chargeur;
		chargeur.Chargement(ParametresChargement{ "BiomeChaud_Plots.obj", ".\\Modeles\\BiomeChaud\\Props\\" });
		auto pGameObject1 = CreationWithBlender::CreateBiomeCollidersCooked(chargeur, "BiomeChaud_Plots.obj", ".\\Modeles\\BiomeChaud\\Props\\", 0.2f, STypeObject::eHardObject, true, true);
		colliders.emplace_back(std::move(pGameObject1), std::pair<int, int>(1, 3));
	}

	// ==================================================================================================================================================== //
	// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
	// ==================================================================================================================================================== //

	void BiomeChaud::InitCows() {
		std::ifstream file("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Cow.txt");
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

	void BiomeChaud::InitTriggChangementBiome() {
		PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);

		if (pPhysXtriggChangBiome != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggChangBiome));
		}
	}

	void BiomeChaud::InitTriggGoalVache() {
		PxRigidStatic* pPhysXtrigg = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_GOAL_VACHE, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerGoalVache);

		if (pPhysXtrigg != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtrigg);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtrigg));
		}
	}

	void BiomeChaud::InitTriggTunnel() {
		PxRigidStatic* pPhysXtriggTunnel1 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_CHAUD_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerEntryTunnel);

		if (pPhysXtriggTunnel1 != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel1);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggTunnel1));
		}

		PxRigidStatic* pPhysXtriggTunnel2 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_CHAUD_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerExitTunnel);

		if (pPhysXtriggTunnel2 != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel2);
			invTriggers.push_back(std::make_unique<PhysXStaticObject>(pPhysXtriggTunnel2));
		}
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CREATION ===================================================================== //
	// ==================================================================================================================================================== //

	// ============================= MAISON ============================= //

	void BiomeChaud::CreateHouse(PxQuat quat) {

		const int nbRandom = std::rand() % 2;
		const PxVec3 size;
		ChargeurOBJ chargeur;

		if (nbRandom == 0)	{ CreateHouse1(quat); }
		else				{ CreateHouse2(quat); }
	}

	void BiomeChaud::CreateHouse1(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHouse(),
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

	void BiomeChaud::CreateHouse2(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHouse2(),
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

	void BiomeChaud::CreateStore(PxQuat quat) {
		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				*ChargeurOBJManager::GetInstance().GetchargeurBiomeWarmStore(),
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

	void BiomeChaud::CreateTree(PxQuat quat, std::pair <int, int> pair) {
		const int nbRandom = std::rand() % 2;
		ChargeurOBJ chargeur;

		chargeur = (nbRandom == 0
			? *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmArbre1()
			: *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmArbre2());

		auto pGameObject = CreationWithBlender::CreateBiomeCollidersRectWithQuat(
				chargeur,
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

	void BiomeChaud::CreateCow(PxQuat quat) {

		const PxVec3 centerToPosCow = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
		const PxVec3 positionCow = centerToPosCow * (RADIUS_PLANET + DIFF_RADIUS_VACHE);
		const PxQuat rotationCow = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosCow);

		animals.push_back(std::make_unique<Vache>(PxTransform(positionCow, rotationCow), true));
	}

	// ==================================================================================================================================================== //
	// =================================================================== REPLACEMENT ==================================================================== //
	// ==================================================================================================================================================== //

	void BiomeChaud::ReplaceCows() {
		std::vector<DynamicMeshObject*> cows = GetCows();

		std::ifstream file("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Cow.txt");
		if (!file.is_open()) { return; }

		std::string line;
		unsigned int indice = 0;
		while (std::getline(file, line)) {
			std::istringstream lineStream(line);
			float rotX, rotY;

			if (lineStream >> rotX >> rotY) {

				const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(PxQuat(rotX, rotY, 0.0f, 1.0f));
				const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + DIFF_RADIUS_VACHE);
				const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

				const PxTransform transform(positionOBJ, rotation);
				cows[indice]->GetRigidDynamic()->setGlobalPose(transform);

				PxRigidDynamic* dynamicActor = cows[indice]->GetRigidDynamic()->is<PxRigidDynamic>();

				if (dynamicActor) {
					dynamicActor->setLinearVelocity(PxVec3(0.0f, 0.0f, 0.0f));
					dynamicActor->setAngularVelocity(PxVec3(0.0f, 0.0f, 0.0f));
				}
			}
			++indice;
		}
		file.close();
	}

	void BiomeChaud::ReplaceBonusMalus() {
		EraseAllBoosts();
		InitBoosts("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Bonus.txt", STypeObject::eTriggerSuperBoost, true);

		AddMysteriesBox("Modeles\\BlenderData\\BiomeChaud\\BiomeChaud_MysteriesBox.txt", true);
		nbMysterieBoxTaken = 0;
	}
} // namespace PM3D
