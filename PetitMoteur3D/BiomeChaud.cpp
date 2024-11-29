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

	//InitReliefs();				// Initialisation des reliefs
	//InitDeathZones();			// Initialisation des zones amenant la mort du joueur (lac et lave)
	//InitBuildings();			// Initialisation des batîments
	//InitProps();				// Initialisation des objets "accessoires" : arbres, ballots de pailles ...
	InitAnimals();				// Initialisation des animaux
	//InitBonusMalus();			// Initialisation des bonus et malus récupérables par le joueur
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
	InitMountainsFlags();
}

void BiomeChaud::InitAnimals() {
	InitCows();
}

void BiomeChaud::InitBonusMalus() {
	InitMalus();
	InitBonus();
	InitMysteries();
}

void BiomeChaud::InitMalus() {

}

void BiomeChaud::InitBonus() {
	InitBoosts();
}

void BiomeChaud::InitTriggers() {
	InitTriggChangementBiome();
}

// ==================================================================================================================================================== //
// ============================================================ INITIALISATION DES RELIEFS ============================================================ //
// ==================================================================================================================================================== //

void BiomeChaud::InitMountains() {
	ChargeurOBJ chargeurMontagne;

	chargeurMontagne.Chargement(ParametresChargement{ "BiomeChaud_Montagne1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne, "BiomeChaud_Montagne1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	chargeurMontagne.Chargement(ParametresChargement{ "BiomeChaud_Montagne2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne, "BiomeChaud_Montagne2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	chargeurMontagne.Chargement(ParametresChargement{ "BiomeChaud_Montagne3.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne, "BiomeChaud_Montagne3.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	chargeurMontagne.Chargement(ParametresChargement{ "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne, "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);
}

void BiomeChaud::InitMountainsArches() {
	ChargeurOBJ chargeuArche;

	chargeuArche.Chargement(ParametresChargement{ "BiomeChaud_Arche1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeuArche, "BiomeChaud_Arche1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	chargeuArche.Chargement(ParametresChargement{ "BiomeChaud_Arche2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeuArche, "BiomeChaud_Arche2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);
}

void BiomeChaud::InitBridges() {
	ChargeurOBJ chargeurPont;

	chargeurPont.Chargement(ParametresChargement{ "BiomeChaud_Pont1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurPont, "BiomeChaud_Pont1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	chargeurPont.Chargement(ParametresChargement{ "BiomeChaud_Pont2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurPont, "BiomeChaud_Pont2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);
}

void BiomeChaud::InitJumps() {
	ChargeurOBJ chargeurSaut;

	chargeurSaut.Chargement(ParametresChargement{ "BiomeChaud_Saut1.obj", ".\\modeles\\BiomeChaud\\Pentes\\" });
	CreateCollidersCookedBlender(chargeurSaut, "BiomeChaud_Saut1.obj", ".\\modeles\\BiomeChaud\\Pentes\\", STypeObject::eHardObject, true);
}

// ==================================================================================================================================================== //
// ========================================================= INITIALISATION DES DEATHS ZONES ========================================================== //
// ==================================================================================================================================================== //

void BiomeChaud::InitLava() {
	ChargeurOBJ chargeurLave;
	chargeurLave.Chargement(ParametresChargement{ "BiomeChaud_Lave.obj", ".\\modeles\\BiomeChaud\\" });
	CreateCollidersCookedBlender(chargeurLave, "BiomeChaud_Lave.obj", ".\\modeles\\BiomeChaud\\", STypeObject::eDeadZone, true);
}

void BiomeChaud::InitWaterZones() {
	ChargeurOBJ chargeurEau;
	chargeurEau.Chargement(ParametresChargement{ "BiomeChaud_Lac1.obj", ".\\modeles\\BiomeChaud\\Eau\\" });
	CreateCollidersCookedBlender(chargeurEau, "BiomeChaud_Lac1.obj", ".\\modeles\\BiomeChaud\\Eau\\", STypeObject::eDeadZone, true);

	chargeurEau.Chargement(ParametresChargement{ "BiomeChaud_Lac2.obj", ".\\modeles\\BiomeChaud\\Eau\\" });
	CreateCollidersCookedBlender(chargeurEau, "BiomeChaud_Lac2.obj", ".\\modeles\\BiomeChaud\\Eau\\", STypeObject::eDeadZone, true);

	chargeurEau.Chargement(ParametresChargement{ "BiomeChaud_Riviere1.obj", ".\\modeles\\BiomeChaud\\Eau\\" });
	CreateCollidersCookedBlender(chargeurEau, "BiomeChaud_Riviere1.obj", ".\\modeles\\BiomeChaud\\Eau\\", STypeObject::eDeadZone, true);

	chargeurEau.Chargement(ParametresChargement{ "BiomeChaud_Riviere2.obj", ".\\modeles\\BiomeChaud\\Eau\\" });
	CreateCollidersCookedBlender(chargeurEau, "BiomeChaud_Riviere2.obj", ".\\modeles\\BiomeChaud\\Eau\\", STypeObject::eDeadZone, true);
}

// ==================================================================================================================================================== //
// =========================================================== INITIALISATION DES BUILDINGS =========================================================== //
// ==================================================================================================================================================== //

void BiomeChaud::InitHouses() {
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\Biomechaud_Maison.txt");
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
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\Biomechaud_Store.txt");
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
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Arbre.txt");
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
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Barriere.txt");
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
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Ballot.txt");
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
				0.5f,
				1.0f,
				STypeObject::eHardObject,
				true,
				true
			);
		}
	}
	file.close();
}

void BiomeChaud::InitMountainsFlags() {
	ChargeurOBJ chargeuDrapeauFrance1;
	chargeuDrapeauFrance1.Chargement(ParametresChargement{ "BiomeChaud_DrapeauFrance1.obj", ".\\modeles\\BiomeChaud\\" });
	CreateCollidersCookedBlender(chargeuDrapeauFrance1, "BiomeChaud_DrapeauFrance1.obj", ".\\modeles\\BiomeChaud\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeuDrapeauFrance2;
	chargeuDrapeauFrance2.Chargement(ParametresChargement{ "BiomeChaud_DrapeauFrance2.obj", ".\\modeles\\BiomeChaud\\" });
	CreateCollidersCookedBlender(chargeuDrapeauFrance2, "BiomeChaud_DrapeauFrance2.obj", ".\\modeles\\BiomeChaud\\", STypeObject::eHardObject, true);
}

// ==================================================================================================================================================== //
// ============================================================ INITIALISATION DES ANIMAUX ============================================================ //
// ==================================================================================================================================================== //

void BiomeChaud::InitCows() {
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Cow.txt");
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

void BiomeChaud::InitBoosts() {
	CreateBoost(PxTransform(501.5f, 250.0f, -221.0f), true);
}

void BiomeChaud::InitMysteries() {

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

// ==================================================================================================================================================== //
// ===================================================================== CREATION ===================================================================== //
// ==================================================================================================================================================== //

// ============================= MAISON ============================= //

void BiomeChaud::CreateHouse(PxQuat quat) {

	int nbRandom = std::rand() % 2;
	float diffRadius;
	PxVec3 size;
	ChargeurOBJ chargeur;

	if (nbRandom == 0)	{ CreateHouse1(quat); }
	else				{ CreateHouse2(quat); }
}

void BiomeChaud::CreateHouse1(PxQuat quat) {
	CreateCollidersPhysXBlenderWithQuat(
		*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHouse(),
		HITBOX_SIZE_HOUSE_1,
		PxQuat(quat.x, quat.y, quat.z, quat.w),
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
		0.5f,
		-2.0f,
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
		0.5f,
		-2.0f,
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

	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Cow.txt");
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