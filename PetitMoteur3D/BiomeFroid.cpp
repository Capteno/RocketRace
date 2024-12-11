#include "stdafx.h"
#include "BiomeFroid.h"

#include <fstream>
#include <sstream>
#include <cstdlib>  

#include "Box.h"

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "TextureManager.h"
#include "ChargeurOBJManager.h"
#include "MoteurWindows.h"

#include "Penguin.h"


// ==================================================================================================================================================== //
// ====================================================================== GETTERS ===================================================================== //
// ==================================================================================================================================================== //
std::vector <DynamicMeshObject*> BiomeFroid::GetPenguins() {
	std::vector <DynamicMeshObject*> penguins;
	for (auto& animal : animals) {
		if (auto* penguin = dynamic_cast<Penguin*>(animal)) {
			penguins.push_back(penguin);
		}
	}
	return penguins;
}

// ==================================================================================================================================================== //
// ==================================================================== OVERRIDE ====================================================================== //
// ==================================================================================================================================================== //


void BiomeFroid::Init() {
	InitReliefs();				// Initialisation des reliefs
	InitMoon();
	//InitDeathZones();			// Initialisation des zones amenant la mort du joueur (lac et lave)
	InitIcyTerrain();
	InitBuildings();			// Initialisation des batîments
	InitProps();				// Initialisation des objets "accessoires" : arbres, ballots de pailles ...
	InitAnimals();				// Initialisation des animaux
	InitTriggers();				// Initialisation des triggers
}

void BiomeFroid::ReplaceAnimals() {
	ReplacePenguins();
}

// ==================================================================================================================================================== //
// ============================================================= INITIALISATIONS GÉNÉRALES ============================================================ //
// ==================================================================================================================================================== //
void BiomeFroid::InitReliefs() {
	InitMountains();
	InitRocks();
	InitExitWall();
}

void BiomeFroid::InitMoon() {
	ChargeurOBJ chargeurMoon;

	chargeurMoon.Chargement(ParametresChargement{ "Moon.obj", ".\\modeles\\Global\\" });
	std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeurMoon);
	pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));
	backSets.push_back(new DirectXMeshObject(std::move(pDirectXOBJ)));
}

void BiomeFroid::InitDeathZones() {
	//InitWaterZones();
}

void BiomeFroid::InitIcyTerrain() {
	//ChargeurOBJ chargeurGlace;
	//chargeurGlace.Chargement(ParametresChargement{ "BiomeFroid_LacGlace.obj", ".\\modeles\\BiomeFroid\\" });
	PxRigidStatic* pPhysXOBJ = PhysXManager::GetInstance().CreateStaticHullWithCooking(INIT_TRANSFORM_PLANET, "BiomeFroid_LacGlace.obj", ".\\modeles\\BiomeFroid\\", false, STypeObject::eIce);
	invTriggers.push_back(new PhysXStaticObject(std::move(pPhysXOBJ)));
}

void BiomeFroid::InitBuildings() {
	InitHouses();
	InitCastle();
}

void BiomeFroid::InitProps() {
	InitTrees();
	
	//=== Barrieres ===//
	InitBarrieres("modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_RocheBarriere.txt", END_TURN_ROCHE);
	InitBarrieres("modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_AvalancheBarriere.txt", END_TURN_AVALANCHE);
	//=== Petit cônes ===//
	InitPetitsCones("modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_RochePetitCone.txt", END_TURN_ROCHE);
	InitPetitsCones("modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_AvalanchePetitCone.txt", END_TURN_AVALANCHE);
	//=== Grands cônes ===//
	InitGrandsCones("modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_RocheGrandCone.txt", END_TURN_ROCHE);
	InitGrandsCones("modeles\\BlenderData\\BiomeFroid\\", "BiomeFroid_AvalancheGrandCone.txt", END_TURN_AVALANCHE);
}

void BiomeFroid::InitAnimals() {
	InitPenguins();
}

void BiomeFroid::InitBoostsMysteries() {
	EraseAllBoostsMysteries();
	//InitBoosts("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Bonus.txt");
	//InitMysteriesBox("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_MysteriesBox.txt");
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

	chargeurMontagne1.Chargement(ParametresChargement{ "BiomeFroid_Montagne1.obj", ".\\modeles\\BiomeFroid\\Montagnes\\"});
	CreateCollidersCookedBlender(chargeurMontagne1, "BiomeFroid_Montagne1.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);

	ChargeurOBJ chargeurMontagne2;
	chargeurMontagne2.Chargement(ParametresChargement{ "BiomeFroid_Montagne2.obj", ".\\modeles\\BiomeFroid\\Montagnes\\"});
	CreateCollidersCookedBlender(chargeurMontagne2, "BiomeFroid_Montagne2.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);

	ChargeurOBJ chargeurMontagne3;
	chargeurMontagne3.Chargement(ParametresChargement{ "BiomeFroid_Montagne3.obj", ".\\modeles\\BiomeFroid\\Montagnes\\"});
	CreateCollidersCookedBlender(chargeurMontagne3, "BiomeFroid_Montagne3.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);
}

void BiomeFroid::InitRocks() {
	ChargeurOBJ chargeurRoche1;
	chargeurRoche1.Chargement(ParametresChargement{ "BiomeFroid_BigRock.obj", ".\\modeles\\BiomeFroid\\Roches\\" });
	CreateCollidersCookedBlender(chargeurRoche1, "BiomeFroid_BigRock.obj", ".\\modeles\\BiomeFroid\\Roches\\", std::pair<int, int>(1, END_TURN_ROCHE), STypeObject::eHardObject, true, false);

	ChargeurOBJ chargeurRoche2;
	chargeurRoche2.Chargement(ParametresChargement{ "BiomeFroid_Avalanche.obj", ".\\modeles\\BiomeFroid\\Roches\\" });
	CreateCollidersCookedBlender(chargeurRoche2, "BiomeFroid_Avalanche.obj", ".\\modeles\\BiomeFroid\\Roches\\", std::pair<int, int>(1, END_TURN_AVALANCHE), STypeObject::eHardObject, true, false);
}

void BiomeFroid::InitExitWall() {
	ChargeurOBJ chargeurExitWall;
	chargeurExitWall.Chargement(ParametresChargement{ "BiomeFroid_ExitWall.obj", ".\\modeles\\BiomeFroid\\" });
	CreateCollidersCookedBlender(chargeurExitWall, "BiomeFroid_ExitWall.obj", ".\\modeles\\BiomeFroid\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);
}

// ==================================================================================================================================================== //
// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
// ==================================================================================================================================================== //


void BiomeFroid::InitWaterZones() {
}

// ==================================================================================================================================================== //
// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
// ==================================================================================================================================================== //
void BiomeFroid::InitHouses() {
	std::ifstream file("modeles\\BlenderData\\BiomeFroid\\BiomeFroid_House.txt");

	if (!file.is_open()) { return; }

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ;

		if (lineStream >> rotX >> rotY >> rotZ) {
			int nbRandom = std::rand() % 3;
			ChargeurOBJ chargeur;
			chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdHouse();

			CreateCollidersPhysXBlenderWithQuat(
				chargeur,
				PxVec3(5.9f, 4.0f, 6.0f),
				PxQuat(rotX, rotY, rotZ, 1.0f),
				std::pair<int, int>(1, INT_MAX),
				0.5f,
				-0.3f,
				STypeObject::eHardObject,
				false,
				true
			);
		}
	}
	file.close();
}

void BiomeFroid::InitCastle() {
	ChargeurOBJ chargeurChateau;
	chargeurChateau.Chargement(ParametresChargement{ "BiomeFroid_Chateau.obj", ".\\modeles\\BiomeFroid\\Maison\\" });
	CreateCollidersCookedBlender(chargeurChateau, "BiomeFroid_Chateau_collider.obj", ".\\modeles\\BiomeFroid\\Maison\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);
}
// ==================================================================================================================================================== //
// ============================================================= INITIALISATION DES PROPS ============================================================= //
// ==================================================================================================================================================== //


void BiomeFroid::InitTrees() {
	std::ifstream file("modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Sapin.txt");

	if (!file.is_open()) {
		return;
	}

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ;

		if (lineStream >> rotX >> rotY >> rotZ) {
			std::vector<PM3D::ChargeurOBJ*> vecArbres = ChargeurOBJManager::GetInstance().GetChargeursArbres();			
			int nbRandom = std::rand() % vecArbres.size();
			PM3D::ChargeurOBJ chargeur = *vecArbres[nbRandom];
			CreateCollidersPhysXBlenderWithQuat(
				chargeur,
				PxVec3(1.1f, 4.0f, 1.1f),
				PxQuat(rotX, rotY, rotZ, 1.0f),
				std::pair<int, int>(1, INT_MAX),
				0.5f,
				-0.3f,
				STypeObject::eHardObject,
				false,
				true
			);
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
			CreateCollidersPhysXBlenderWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdBarriere(),
				PxVec3(0.75f, 1.5f, 4.0f),
				PxQuat(rotX, rotY, rotZ, 1.0f),
				std::pair<int, int>(1, endTurn),
				0.5f,
				+0.0f,
				STypeObject::eHardObject,
				true,
				false
			);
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
			CreateCollidersPhysXBlenderWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdPetitCone(),
				PxVec3(0.75f, 0.75f, 0.75f),
				PxQuat(rotX, rotY, rotZ, 1.0f),
				std::pair<int, int>(1, endTurn),
				0.5f,
				+0.0f,
				STypeObject::eHardObject,
				true,
				false
			);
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
			CreateCollidersPhysXBlenderWithQuat(
				*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdGrandCone(),
				PxVec3(1.0f, 1.0f, 1.0f),
				PxQuat(rotX, rotY, rotZ, 1.0f),
				std::pair<int, int>(1, endTurn),
				0.5f,
				+0.0f,
				STypeObject::eHardObject,
				true,
				false
			);
		}
	}
	file.close();
}

// ==================================================================================================================================================== //
// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
// ==================================================================================================================================================== //

void BiomeFroid::InitPenguins() {
	std::ifstream file("modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Penguin.txt");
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

// ==================================================================================================================================================== //
// ========================================================= INITIALISATION DES BONUS / MALUS ========================================================= //
// ==================================================================================================================================================== //

void BiomeFroid::EraseAllBoostsMysteries() {
	EraseAllMysteries();
	EraseAllBoosts();
}

void BiomeFroid::EraseAllBoosts() {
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

void BiomeFroid::EraseAllMysteries() {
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

void BiomeFroid::InitTriggChangementBiome() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);
	
	if (pPhysXtriggChangBiome != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void BiomeFroid::InitTriggTunnel() {
	PxRigidStatic* pPhysXtriggTunnel1 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_FROID_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerEntryTunnel);

	if (pPhysXtriggTunnel1 != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggTunnel1);
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggTunnel1);
		invTriggers.push_back(pObjectMur);
	}

	PxRigidStatic* pPhysXtriggTunnel2 = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_TUNNEL_FROID_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerExitTunnel);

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

void BiomeFroid::CreateHouse(PxQuat quat) {

	int nbRandom = std::rand() % 2;
	float diffRadius;
	PxVec3 size;
	ChargeurOBJ chargeur;

	if (nbRandom == 0) { CreateHouse1(quat); }
	else { CreateHouse2(quat); }
}

void BiomeFroid::CreateHouse1(PxQuat quat) {
	CreateCollidersPhysXBlenderWithQuat(
		*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdHouse(),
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

void BiomeFroid::CreateHouse2(PxQuat quat) {
	CreateCollidersPhysXBlenderWithQuat(
		*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdHouse(),
		HITBOX_SIZE_HOUSE_2,
		PxQuat(quat.x, quat.y, -quat.z, quat.w),
		std::pair<int, int>(1, INT_MAX),
		0.5f,
		DIFF_RADIUS_HOUSE_2,
		STypeObject::eHardObject,
		true,
		true
	);
}

// ======================== PENGUIN =========================//
void BiomeFroid::CreatePenguin(PxQuat quat) {
	const PxVec3 centerToPosPenguin = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
	const PxVec3 positionPenguin = centerToPosPenguin * (RADIUS_PLANET + DIFF_RADIUS_PENGUIN);
	const PxQuat rotationPenguin = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosPenguin);

	const int nbRandom = std::rand() % 2;
	if (nbRandom == 0) { 
		Penguin* pPenguin = new Penguin(PxTransform(positionPenguin, rotationPenguin), false, false);
		animals.push_back(pPenguin);
	}
	else { 
		Penguin* pPenguin = new Penguin(PxTransform(positionPenguin, rotationPenguin), false, true);
		animals.push_back(pPenguin);
	}
}


// ==================================================================================================================================================== //
// =================================================================== REPLACEMENT ==================================================================== //
// ==================================================================================================================================================== //

void BiomeFroid::ReplacePenguins() {
	std::vector<DynamicMeshObject*> penguins = GetPenguins();

	std::ifstream file("modeles\\BlenderData\\BiomeFroid\\BiomeFroid_Penguin.txt");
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

			PxTransform transform(positionOBJ, rotation);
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

void BiomeFroid::ReplaceBonusMalus() {
	EraseAllBoosts();
	//InitBoosts("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_Bonus.txt");

	//AddMysteriesBox("modeles\\BlenderData\\BiomeChaud\\BiomeChaud_MysteriesBox.txt");
	nbMysterieBoxTaken = 0;
}