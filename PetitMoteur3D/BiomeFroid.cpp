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
	InitExitWall();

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
	InitCastle();
}

void BiomeFroid::InitProps() {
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
	ChargeurOBJ chargeurMontagne1; 
	//chargeurMontagne.Chargement(ParametresChargement{ "montagnesFroid.obj", ".\\modeles\\BiomeFroid\\Montagnes\\" });
	//CreateCollidersCookedBlender(chargeurMontagne, "montagnesFroid.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", STypeObject::eHardObject, false);

	chargeurMontagne1.Chargement(ParametresChargement{ "BiomeFroid_Montagne1.obj", ".\\modeles\\BiomeFroid\\Montagnes\\"});
	CreateCollidersCookedBlender(chargeurMontagne1, "BiomeFroid_Montagne1.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);

	ChargeurOBJ chargeurMontagne2;
	chargeurMontagne2.Chargement(ParametresChargement{ "BiomeFroid_Montagne2.obj", ".\\modeles\\BiomeFroid\\Montagnes\\"});
	CreateCollidersCookedBlender(chargeurMontagne2, "BiomeFroid_Montagne2.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);

	ChargeurOBJ chargeurMontagne3;
	chargeurMontagne3.Chargement(ParametresChargement{ "BiomeFroid_Montagne3.obj", ".\\modeles\\BiomeFroid\\Montagnes\\"});
	CreateCollidersCookedBlender(chargeurMontagne3, "BiomeFroid_Montagne3.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);
	// ... //
}

void BiomeFroid::InitExitWall() {
	ChargeurOBJ chargeurExitWall;
	chargeurExitWall.Chargement(ParametresChargement{ "BiomeFroid_ExitWall.obj", ".\\modeles\\BiomeFroid\\" });
	CreateCollidersCookedBlender(chargeurExitWall, "BiomeFroid_ExitWall.obj", ".\\modeles\\BiomeFroid\\", std::pair<int, int>(1, INT_MAX), STypeObject::eHardObject, true, false);
}

// ==================================================================================================================================================== //
// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
// ==================================================================================================================================================== //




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
				-2.0f,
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