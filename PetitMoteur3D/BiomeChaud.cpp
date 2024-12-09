#include "stdafx.h"
#include "BiomeChaud.h"

#include <fstream>
#include <sstream>
#include <cstdlib>

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "TextureManager.h"
#include "ChargeurOBJManager.h"
#include "MoteurWindows.h"

#include "Vache.h"

// ==================================================================================================================================================== //
// ====================================================================== GETTERS ===================================================================== //
// ==================================================================================================================================================== //

std::vector <DynamicMeshObject*> BiomeChaud::GetCows() {
	std::vector <DynamicMeshObject*> cows;
	for (auto& animal : animals) {
		if (auto* cow = dynamic_cast<Vache*>(animal)) {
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
}

void BiomeChaud::InitAnimals() {
	InitCows();
}

void BiomeChaud::InitBoostsMysteries() {
	EraseAllBoostsMysteries();
	InitBoosts("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Bonus.txt");
	InitMysteriesBox("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_MysteriesBox.txt");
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

	chargeurMontagne1.Chargement(ParametresChargement{ "BiomeChaud_Montagne1.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne1, "BiomeChaud_Montagne1.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);

	chargeurMontagne2.Chargement(ParametresChargement{ "BiomeChaud_Montagne2.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne2, "BiomeChaud_Montagne2.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);

	chargeurMontagne3.Chargement(ParametresChargement{ "BiomeChaud_Montagne3.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne3, "BiomeChaud_Montagne3.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);

	chargeurMontagne4.Chargement(ParametresChargement{ "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne4, "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);

	chargeurMontagne5.Chargement(ParametresChargement{ "BiomeChaud_Montagne5.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne5, "BiomeChaud_Montagne5.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);
}

void BiomeChaud::InitMountainsArches() {
	ChargeurOBJ chargeurArche1;
	ChargeurOBJ chargeurArche2;

	chargeurArche1.Chargement(ParametresChargement{ "BiomeChaud_Arche1.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Arches\\" });
	CreateCollidersCookedBlender(chargeurArche1, "BiomeChaud_Arche1.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Arches\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);

	chargeurArche2.Chargement(ParametresChargement{ "BiomeChaud_Arche2.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Arches\\" });
	CreateCollidersCookedBlender(chargeurArche2, "BiomeChaud_Arche2.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Arches\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);
}

void BiomeChaud::InitBridges() {
	ChargeurOBJ chargeurPont1;
	ChargeurOBJ chargeurPont2;

	chargeurPont1.Chargement(ParametresChargement{ "BiomeChaud_Pont1.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Ponts\\" });
	CreateCollidersCookedBlender(chargeurPont1, "BiomeChaud_Pont1.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Ponts\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);

	chargeurPont2.Chargement(ParametresChargement{ "BiomeChaud_Pont2.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Ponts\\" });
	CreateCollidersCookedBlender(chargeurPont2, "BiomeChaud_Pont2.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Ponts\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);
}

void BiomeChaud::InitJumps() {
	ChargeurOBJ chargeurSaut1;

	chargeurSaut1.Chargement(ParametresChargement{ "BiomeChaud_Saut1.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Jumps\\" });
	CreateCollidersCookedBlender(chargeurSaut1, "BiomeChaud_Saut1.obj", ".\\modeles\\BiomeChaud\\Reliefs\\Jumps\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);
}

void BiomeChaud::InitExitWall() {
	ChargeurOBJ chargeurExitWall;
	chargeurExitWall.Chargement(ParametresChargement{ "BiomeChaud_ExitWall.obj", ".\\modeles\\BiomeChaud\\Reliefs\\" });
	CreateCollidersCookedBlender(chargeurExitWall, "BiomeChaud_ExitWall.obj", ".\\modeles\\BiomeChaud\\Reliefs\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);
}

// ==================================================================================================================================================== //
// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
// ==================================================================================================================================================== //

void BiomeChaud::InitLava() {
	ChargeurOBJ chargeurLave;
	chargeurLave.Chargement(ParametresChargement{ "BiomeChaud_Lave.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Lave\\" });
	CreateCollidersCookedBlender(chargeurLave, "BiomeChaud_Lave.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Lave\\", std::pair<int, int>(1, INT_MAX), STypeObject::eDeadZone, false, false);
}

void BiomeChaud::InitWaterZones() {
	ChargeurOBJ chargeurLac1;
	ChargeurOBJ chargeurLac2;
	ChargeurOBJ chargeurRiviere11;
	ChargeurOBJ chargeurRiviere12;
	ChargeurOBJ chargeurRiviere21;
	ChargeurOBJ chargeurRiviere22;

	chargeurLac1.Chargement(ParametresChargement{ "BiomeChaud_Lac1.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Lac\\" });
	CreateCollidersCookedBlender(chargeurLac1, "BiomeChaud_Lac1.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Lac\\", std::pair<int, int>(1, INT_MAX), STypeObject::eDeadZone, false, true);

	chargeurLac2.Chargement(ParametresChargement{ "BiomeChaud_Lac2.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Lac\\" });
	CreateCollidersCookedBlender(chargeurLac2, "BiomeChaud_Lac2.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Lac\\", std::pair<int, int>(1, INT_MAX), STypeObject::eDeadZone, false, true);

	chargeurRiviere11.Chargement(ParametresChargement{ "BiomeChaud_Riviere1-1.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Riviere\\" });
	CreateCollidersCookedBlender(chargeurRiviere11, "BiomeChaud_Riviere1-1.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Riviere\\", std::pair<int, int>(1, INT_MAX), STypeObject::eDeadZone, false, true);

	chargeurRiviere12.Chargement(ParametresChargement{ "BiomeChaud_Riviere1-2.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Riviere\\" });
	CreateCollidersCookedBlender(chargeurRiviere12, "BiomeChaud_Riviere1-2.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Riviere\\", std::pair<int, int>(1, INT_MAX), STypeObject::eDeadZone, false, true);

	chargeurRiviere21.Chargement(ParametresChargement{ "BiomeChaud_Riviere2-1.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Riviere\\" });
	CreateCollidersCookedBlender(chargeurRiviere21, "BiomeChaud_Riviere2-1.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Riviere\\", std::pair<int, int>(1, INT_MAX), STypeObject::eDeadZone, false, true);

	chargeurRiviere22.Chargement(ParametresChargement{ "BiomeChaud_Riviere2-2.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Riviere\\" });
	CreateCollidersCookedBlender(chargeurRiviere22, "BiomeChaud_Riviere2-2.obj", ".\\modeles\\BiomeChaud\\DeathZones\\Riviere\\", std::pair<int, int>(1, INT_MAX), STypeObject::eDeadZone, false, true);
}

// ==================================================================================================================================================== //
// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
// ==================================================================================================================================================== //

void BiomeChaud::InitHouses() {
	std::ifstream file("modeles\\BlenderData\\BiomeChaud\\Biomechaud_Maison.txt");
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
	std::ifstream file("modeles\\BlenderData\\BiomeChaud\\Biomechaud_Store.txt");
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
	std::ifstream file("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Arbre.txt");
	if (!file.is_open()) { return; }

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY;

		if (lineStream >> rotX >> rotY) {
			CreateTree(PxQuat(rotX, rotY, 0.0f, 1.0f));
		}
	}
	file.close();
}

void BiomeChaud::InitBarriers() {
	std::ifstream file("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Barriere.txt");
	if (!file.is_open()) { return; }

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ;
		if (lineStream >> rotX >> rotY) {
			CreateCollidersPhysXBlenderWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmBarriere(),
				PxVec3(0.75f, 4.0f, 10.0f),
				PxQuat(rotX, rotY, 0.0f, 1.0f),
				std::pair<int, int>(1, INT_MAX),
				0.5f,
				+2.0f,
				STypeObject::eHardObject,
				true,
				false
			);
		}
	}
	file.close();
}

void BiomeChaud::InitHaybales() {
	std::ifstream file("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Ballot.txt");
	if (!file.is_open()) { return; }

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ, rotW;

		if (lineStream >> rotX >> rotY >> rotZ >> rotW) {
			CreateCollidersPhysXBlenderWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmBallot(),
				PxVec3(2.0f, 2.0f, 3.85f),
				PxQuat(rotX, rotY, 0.0f, 1.0f),
				std::pair<int, int>(1, INT_MAX),
				0.5f,
				1.5f,
				STypeObject::eHardObject,
				true,
				true
			);
		}
	}
	file.close();
}

void BiomeChaud::InitFlags() {
	ChargeurOBJ chargeuDrapeauFrance1;
	chargeuDrapeauFrance1.Chargement(ParametresChargement{ "BiomeChaud_DrapeauFrance1.obj", ".\\modeles\\BiomeChaud\\Props\\" });
	CreateCollidersCookedBlender(chargeuDrapeauFrance1, "BiomeChaud_DrapeauFrance1.obj", ".\\modeles\\BiomeChaud\\Props\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);

	ChargeurOBJ chargeuDrapeauFrance2;
	chargeuDrapeauFrance2.Chargement(ParametresChargement{ "BiomeChaud_DrapeauFrance2.obj", ".\\modeles\\BiomeChaud\\Props\\" });
	CreateCollidersCookedBlender(chargeuDrapeauFrance2, "BiomeChaud_DrapeauFrance2.obj", ".\\modeles\\BiomeChaud\\Props\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, true);
}

// ==================================================================================================================================================== //
// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
// ==================================================================================================================================================== //

void BiomeChaud::InitCows() {
	std::ifstream file("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Cow.txt");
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
// ========================================================= INITIALISATION DES BONUS / MALUS ========================================================= //
// ==================================================================================================================================================== //

void BiomeChaud::EraseAllBoostsMysteries() {
	EraseAllMysteries();
	EraseAllBoosts();
}

void BiomeChaud::EraseAllBoosts() {
	if (visTriggers.size() > 0) {
		visTriggers.erase(
			std::remove_if(visTriggers.begin(), visTriggers.end(),
				[](const auto& visTrigger) {
					PxShape* pShape;
					visTrigger->GetRigidStatic()->getShapes(&pShape, 1);
					if (!pShape) return false;
					return pShape->getSimulationFilterData().word0 == STypeObject::eTriggerBoost;
				}),
			visTriggers.end()
		);
	}
}

void BiomeChaud::EraseAllMysteries() {
	if (visTriggers.size() > 0) {
		visTriggers.erase(
			std::remove_if(visTriggers.begin(), visTriggers.end(),
				[](const auto& visTrigger) {
					PxShape* pShape;
					visTrigger->GetRigidStatic()->getShapes(&pShape, 1);
					if (!pShape) return false;
					return pShape->getSimulationFilterData().word0 == STypeObject::eTriggerMysterieBox;
				}),
			visTriggers.end()
		);
	}
}

// ==================================================================================================================================================== //
// ============================================================ INITIALISATION DES TRIGGERS =========================================================== //
// ==================================================================================================================================================== //


void BiomeChaud::InitTriggChangementBiome() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);

	if (pPhysXtriggChangBiome != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void BiomeChaud::InitTriggGoalVache() {
	PxRigidStatic* pPhysXtrigg = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_GOAL_VACHE, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerGoalVache);

	if (pPhysXtrigg != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtrigg);
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtrigg);
		invTriggers.push_back(pObjectMur);
	}
}

void BiomeChaud::InitTriggTunnel() {
	PxRigidStatic* pPhysXtriggTunnel1 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_CHAUD_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerEntryTunnel);

	if (pPhysXtriggTunnel1 != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel1);
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggTunnel1);
		invTriggers.push_back(pObjectMur);
	}

	PxRigidStatic* pPhysXtriggTunnel2 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_CHAUD_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerExitTunnel);

	if (pPhysXtriggTunnel2 != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel2);
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggTunnel2);
		invTriggers.push_back(pObjectMur);
	}
}

// ==================================================================================================================================================== //
// ===================================================================== CREATION ===================================================================== //
// ==================================================================================================================================================== //

// ============================= MAISON ============================= //

void BiomeChaud::CreateHouse(PxQuat quat) {

	const int nbRandom = std::rand() % 2;
	float diffRadius = 0.0f;
	const PxVec3 size;
	ChargeurOBJ chargeur;

	if (nbRandom == 0)	{ CreateHouse1(quat); }
	else				{ CreateHouse2(quat); }
}

void BiomeChaud::CreateHouse1(PxQuat quat) {
	CreateCollidersPhysXBlenderWithQuat(
		*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHouse(),
		HITBOX_SIZE_HOUSE_1,
		PxQuat(quat.x, quat.y, quat.z, quat.w),
		std::pair<int, int>(1, INT_MAX),
		0.5f,
		DIFF_RADIUS_HOUSE_1,
		STypeObject::eHardObject,
		true,
		true
	);
}

void BiomeChaud::CreateHouse2(PxQuat quat) {
	CreateCollidersPhysXBlenderWithQuat(
		*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHouse2(),
		HITBOX_SIZE_HOUSE_2,
		PxQuat(quat.x, quat.y, quat.z, quat.w),
		std::pair<int, int>(1, INT_MAX),
		0.5f,
		DIFF_RADIUS_HOUSE_2,
		STypeObject::eHardObject,
		true,
		true
	);
}

// ============================= STORE ============================= //

void BiomeChaud::CreateStore(PxQuat quat) {
	CreateCollidersPhysXBlenderWithQuat(
		*ChargeurOBJManager::GetInstance().GetchargeurBiomeWarmStore(),
		PxVec3(9.0f, 4.0f, 7.0f),
		PxQuat(quat.x, quat.y, quat.z, quat.w),
		std::pair<int, int>(1, INT_MAX),
		0.5f,
		-0.7f,
		STypeObject::eHardObject,
		true,
		true
	);
}

// ============================= ARBRE ============================= //

void BiomeChaud::CreateTree(PxQuat quat) {
	int nbRandom = std::rand() % 2;
	ChargeurOBJ chargeur;

	chargeur = (nbRandom == 0
		? *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmArbre1()
		: *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmArbre2()); // Génération aléatoire pour le choix de l'obj de l'arbre

	CreateCollidersPhysXBlenderWithQuat(
		chargeur,
		PxVec3(1.1f, 4.0f, 1.1f),
		PxQuat(quat.x, quat.y, quat.z, quat.w),
		std::pair<int, int>(1, INT_MAX),
		0.5f,
		-1.0f,
		STypeObject::eHardObject,
		true,
		true
	);
}

// ============================= VACHE ============================= //

void BiomeChaud::CreateCow(PxQuat quat) {

	const PxVec3 centerToPosCow = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
	const PxVec3 positionCow = centerToPosCow * (RADIUS_PLANET + DIFF_RADIUS_VACHE);
	const PxQuat rotationCow = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosCow);

	Vache* pVache = new Vache(PxTransform(positionCow, rotationCow), true);
	animals.push_back(pVache);
}

// ==================================================================================================================================================== //
// =================================================================== REPLACEMENT ==================================================================== //
// ==================================================================================================================================================== //

void BiomeChaud::ReplaceCows() {
	std::vector<DynamicMeshObject*> cows = GetCows();

	std::ifstream file("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Cow.txt");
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

			PxTransform transform(positionOBJ, rotation);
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
	InitBoosts("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Bonus.txt");

	AddMysteriesBox("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_MysteriesBox.txt");
	nbMysterieBoxTaken = 0;
}