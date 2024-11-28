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

void BiomeChaud::Init() {
	InitTriggBiomeWarmToCold();

	//InitMountainsBiomeWarm();

	//InitLavaBiomeWarm();

	//InitWaterZonesBiomeWarm();

	//InitInclinesBiomeWarm();

	//InitHousesBiomeWarm();

	//InitTreesBiomeWarm();

	//InitBarriersBiomeWarm();

	//InitHaybalesBiomeWarm();

	//InitBoostsBiomeWarm();

	//InitCowsBiomeWarm();
}

void BiomeChaud::InitTriggBiomeWarmToCold() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER); // INUTILE ?
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void BiomeChaud::InitMountainsBiomeWarm() {
	ChargeurOBJ chargeurMontagne1;
	chargeurMontagne1.Chargement(ParametresChargement{ "BiomeChaud_Montagne1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne1, "BiomeChaud_Montagne1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeurMontagne2;
	chargeurMontagne2.Chargement(ParametresChargement{ "BiomeChaud_Montagne2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne2, "BiomeChaud_Montagne2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeurMontagne3;
	chargeurMontagne3.Chargement(ParametresChargement{ "BiomeChaud_Montagne3.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne3, "BiomeChaud_Montagne3.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeurMontagne4;
	chargeurMontagne4.Chargement(ParametresChargement{ "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne4, "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeuArche1;
	chargeuArche1.Chargement(ParametresChargement{ "BiomeChaud_Arche1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeuArche1, "BiomeChaud_Arche1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeuArche2;
	chargeuArche2.Chargement(ParametresChargement{ "BiomeChaud_Arche2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeuArche2, "BiomeChaud_Arche2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeuPont1;
	chargeuPont1.Chargement(ParametresChargement{ "BiomeChaud_Pont1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeuPont1, "BiomeChaud_Pont1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeuPont2;
	chargeuPont2.Chargement(ParametresChargement{ "BiomeChaud_Pont2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeuPont2, "BiomeChaud_Pont2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeuDrapeauFrance1;
	chargeuDrapeauFrance1.Chargement(ParametresChargement{ "BiomeChaud_DrapeauFrance1.obj", ".\\modeles\\BiomeChaud\\" });
	CreateCollidersCookedBlender(chargeuDrapeauFrance1, "BiomeChaud_DrapeauFrance1.obj", ".\\modeles\\BiomeChaud\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeuDrapeauFrance2;
	chargeuDrapeauFrance2.Chargement(ParametresChargement{ "BiomeChaud_DrapeauFrance2.obj", ".\\modeles\\BiomeChaud\\" });
	CreateCollidersCookedBlender(chargeuDrapeauFrance2, "BiomeChaud_DrapeauFrance2.obj", ".\\modeles\\BiomeChaud\\", STypeObject::eHardObject, true);
}

void BiomeChaud::InitLavaBiomeWarm() {
	ChargeurOBJ chargeurLave;
	chargeurLave.Chargement(ParametresChargement{ "BiomeChaud_Lave.obj", ".\\modeles\\BiomeChaud\\" });
	CreateCollidersCookedBlender(chargeurLave, "BiomeChaud_Lave.obj", ".\\modeles\\BiomeChaud\\", STypeObject::eDeadZone, true);
}

void BiomeChaud::InitWaterZonesBiomeWarm() {
	ChargeurOBJ chargeurLac1;
	chargeurLac1.Chargement(ParametresChargement{ "BiomeChaud_Lac1.obj", ".\\modeles\\BiomeChaud\\Eau\\" });
	CreateCollidersCookedBlender(chargeurLac1, "BiomeChaud_Lac1.obj", ".\\modeles\\BiomeChaud\\Eau\\", STypeObject::eDeadZone, true);

	ChargeurOBJ chargeurLac2;
	chargeurLac2.Chargement(ParametresChargement{ "BiomeChaud_Lac2.obj", ".\\modeles\\BiomeChaud\\Eau\\" });
	CreateCollidersCookedBlender(chargeurLac2, "BiomeChaud_Lac2.obj", ".\\modeles\\BiomeChaud\\Eau\\", STypeObject::eDeadZone, true);

	ChargeurOBJ chargeurRiviere1;
	chargeurRiviere1.Chargement(ParametresChargement{ "BiomeChaud_Riviere1.obj", ".\\modeles\\BiomeChaud\\Eau\\" });
	CreateCollidersCookedBlender(chargeurRiviere1, "BiomeChaud_Riviere1.obj", ".\\modeles\\BiomeChaud\\Eau\\", STypeObject::eDeadZone, true);

	ChargeurOBJ chargeurRiviere2;
	chargeurRiviere2.Chargement(ParametresChargement{ "BiomeChaud_Riviere2.obj", ".\\modeles\\BiomeChaud\\Eau\\" });
	CreateCollidersCookedBlender(chargeurRiviere2, "BiomeChaud_Riviere2.obj", ".\\modeles\\BiomeChaud\\Eau\\", STypeObject::eDeadZone, true);
}

void BiomeChaud::InitInclinesBiomeWarm() {
	ChargeurOBJ chargeurSaut1;
	chargeurSaut1.Chargement(ParametresChargement{ "BiomeChaud_Saut1.obj", ".\\modeles\\BiomeChaud\\Pentes\\" });
	CreateCollidersCookedBlender(chargeurSaut1, "BiomeChaud_Saut1.obj", ".\\modeles\\BiomeChaud\\Pentes\\", STypeObject::eHardObject, true);
}

void BiomeChaud::InitTreesBiomeWarm() {

	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Arbre.txt");
	if (!file.is_open()) {
		return;
	}

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY;

		if (lineStream >> rotX >> rotY) {
			int nbRandom = std::rand() % 2;
			ChargeurOBJ chargeur;
			chargeur = (nbRandom == 0
				? *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmArbre1()
				: *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmArbre2()); // Génération aléatoire pour le choix de l'obj de l'arbre

			CreateCollidersPhysXBlenderWithQuat(
				chargeur,
				PxVec3(1.1f, 4.0f, 1.1f),
				PxQuat(rotX, rotY, 0.0f, 1.0f),
				0.5f,
				-2.0f,
				STypeObject::eHardObject,
				true,
				true
			);
		}
	}
	file.close();
}

void BiomeChaud::InitHaybalesBiomeWarm() {
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Ballot.txt");
	if (!file.is_open()) {
		return;
	}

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

void BiomeChaud::InitBarriersBiomeWarm() {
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

void BiomeChaud::InitHousesBiomeWarm() {
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\Biomechaud_Maison.txt");

	if (!file.is_open()) {
		return;
	}

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, diffRadius;
		PxVec3 size;

		if (lineStream >> rotX >> rotY) {
			int nbRandom = std::rand() % 2;
			ChargeurOBJ chargeur;
			if (nbRandom == 0) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHouse();
				diffRadius = -2.0f;
				size = PxVec3(9.0f, 4.0f, 7.0f);
			}
			else {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHouse2();
				diffRadius = -0.7f;
				size = PxVec3(5.9f, 4.0f, 6.0f);
			}

			CreateCollidersPhysXBlenderWithQuat(
				chargeur,
				size,
				PxQuat(rotX, rotY, 0.0f, 1.0f),
				0.5f,
				diffRadius,
				STypeObject::eHardObject,
				true,
				true
			);
		}
	}
	file.close();

	std::ifstream file2("modeles\\Blender data\\BiomeChaud\\Biomechaud_Store.txt");

	if (!file2.is_open()) {
		return;
	}

	std::string line2;
	while (std::getline(file2, line2)) {
		std::istringstream lineStream(line2);
		float rotX, rotY;

		if (lineStream >> rotX >> rotY) {

			CreateCollidersPhysXBlenderWithQuat(
				*ChargeurOBJManager::GetInstance().GetchargeurBiomeWarmStore(),
				PxVec3(9.0f, 4.0f, 7.0f),
				PxQuat(rotX, rotY, 0.0f, 1.0f),
				0.5f,
				-2.0f,
				STypeObject::eHardObject,
				true,
				true
			);
		}
	}
	file2.close();
}

void BiomeChaud::InitBoostsBiomeWarm() {
	CreateBoost(PxTransform(501.5f, 250.0f, -221.0f), true);
}

void BiomeChaud::InitCowsBiomeWarm() {
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Cow.txt");
	if (!file.is_open()) {
		return;
	}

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