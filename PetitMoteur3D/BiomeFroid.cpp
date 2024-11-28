#include "stdafx.h"
#include "BiomeFroid.h"

#include <fstream>
#include <sstream>
#include <cstdlib>  

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "TextureManager.h"
#include "ChargeurOBJManager.h"
#include "MoteurWindows.h"

void BiomeFroid::Init() {
	InitReliefs();				// Initialisation des reliefs
	//InitDeathZones();			// Initialisation des zones amenant la mort du joueur (lac et lave)
	InitBuildings();			// Initialisation des batîments
	InitProps();				// Initialisation des objets "accessoires" : arbres, ballots de pailles ...
	InitAnimals();				// Initialisation des animaux
	InitBonusMalus();			// Initialisation des bonus et malus récupérables par le joueur
	InitTriggers();				// Initialisation des triggers
}

// ==================================================================================================================================================== //
// ============================================================= INITIALISATIONS GÉNÉRALES ============================================================ //
// ==================================================================================================================================================== //
void BiomeFroid::InitReliefs() {
	InitMountains();
	//InitMountainsArches();
	//InitBridges();
	//InitJumps();
}

void BiomeFroid::InitDeathZones() {
	//InitLava();
	//InitWaterZones();
}

void BiomeFroid::InitBuildings() {
	InitHouses();
	//InitStores();
}

void BiomeFroid::InitProps() {
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdSapin());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbreSansFeuilles());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre1());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre2());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre3());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre4());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre5());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre6());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre7());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre8());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre9());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre10());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre11());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre12());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre13());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre14());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre15());
	chargeursArbres.push_back(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre16());

	InitTrees();
	//InitBarriers();
	//InitHaybales();
	//InitMountainsFlags();
}

void BiomeFroid::InitAnimals() {
	//InitCows();
}

void BiomeFroid::InitBonusMalus() {
	InitMalus();
	InitBonus();
	//InitMysteries();
}

void BiomeFroid::InitMalus() {

}

void BiomeFroid::InitBonus() {
	//InitBoosts();
}

void BiomeFroid::InitTriggers() {
	InitTriggChangementBiome();
}



// ==================================================================================================================================================== //
// ============================================================ INITIALISATION DES RELIEFS ============================================================ //
// ==================================================================================================================================================== //

void BiomeFroid::InitMountains() {
	ChargeurOBJ chargeurMontagne;

	chargeurMontagne.Chargement(ParametresChargement{ "montagnesFroid.obj", ".\\modeles\\BiomeFroid\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne, "montagnesFroid.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", STypeObject::eHardObject, false);

	// ... //
}



// ==================================================================================================================================================== //
// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
// ==================================================================================================================================================== //




// ==================================================================================================================================================== //
// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
// ==================================================================================================================================================== //
void BiomeFroid::InitHouses() {
	std::ifstream file("modeles\\Blender data\\BiomeFroid\\BiomeFroid_House.txt");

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
				0.5f,
				-2.0f,
				STypeObject::eHardObject,
				false,
				true
			);
		}
	}
	file.close();
}


// ==================================================================================================================================================== //
// ============================================================= INITIALISATION DES PROPS ============================================================= //
// ==================================================================================================================================================== //


void BiomeFroid::InitTrees() {
	std::ifstream file("modeles\\Blender data\\BiomeFroid\\BiomeFroid_Sapin.txt");

	if (!file.is_open()) {
		return;
	}

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ;

		if (lineStream >> rotX >> rotY >> rotZ) {
			int nbRandom = std::rand() % chargeursArbres.size();
			ChargeurOBJ chargeur = chargeursArbres[nbRandom];
			CreateCollidersPhysXBlenderWithQuat(
				chargeur,
				PxVec3(1.1f, 4.0f, 1.1f),
				PxQuat(rotX, rotY, rotZ, 1.0f),
				0.5f,
				-2.0f,
				STypeObject::eHardObject,
				false,
				true
			);
		}
	}
	file.close();
}

// ==================================================================================================================================================== //
// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
// ==================================================================================================================================================== //



// ==================================================================================================================================================== //
// ========================================================= INITIALISATION DES BONUS / MALUS ========================================================= //
// ==================================================================================================================================================== //



// ==================================================================================================================================================== //
// ============================================================ INITIALISATION DES TRIGGERS =========================================================== //
// ==================================================================================================================================================== //

void BiomeFroid::InitTriggChangementBiome() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER); // INUTILE ?
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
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


	/*int nbRandom = std::rand() % 2;
	ChargeurOBJ chargeur;
	chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdHouse();*/

	//CreateCollidersPhysXBlenderWithQuat(
	//	chargeur,
	//	PxVec3(5.9f, 4.0f, 6.0f),
	//	PxQuat(rotX, rotY, rotZ, 1.0f),
	//	0.5f,
	//	-2.0f,
	//	STypeObject::eHardObject,
	//	false,
	//	true
	//);
}

void BiomeFroid::CreateHouse1(PxQuat quat) {
	CreateCollidersPhysXBlenderWithQuat(
		*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdHouse(),
		HITBOX_SIZE_HOUSE_1,
		PxQuat(quat.x, quat.y, quat.z, quat.w),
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
		0.5f,
		DIFF_RADIUS_HOUSE_2,
		STypeObject::eHardObject,
		true,
		true
	);
}