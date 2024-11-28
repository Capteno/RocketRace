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
	InitTriggBiomeColdToWarm();

	//InitMountainsBiomeCold();

	//InitHousesBiomeCold();

	//InitTreesBiomeCold();
}

void BiomeFroid::InitTriggBiomeColdToWarm() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER); // INUTILE ?
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void BiomeFroid::InitMountainsBiomeCold() {
	ChargeurOBJ chargeurMontagne1;
	chargeurMontagne1.Chargement(ParametresChargement{ "montagnesFroid.obj", ".\\modeles\\BiomeFroid\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne1, "montagnesFroid.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", STypeObject::eHardObject, false);

	// ... //
}

void BiomeFroid::InitTreesBiomeCold() {
	std::ifstream file("modeles\\Blender data\\BiomeFroid\\BiomeFroid_Sapin.txt");

	if (!file.is_open()) {
		return;
	}

	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ;

		if (lineStream >> rotX >> rotY >> rotZ) {
			int nbRandom = std::rand() % 17;
			ChargeurOBJ chargeur;

			if (nbRandom == 0) { // Génération aléatoire pour le choix de l'obj de l'arbre
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdSapin();
			}
			else if (nbRandom == 1) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbreSansFeuilles();
			}
			else if (nbRandom == 2) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre1();
			}
			else if (nbRandom == 3) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre2();
			}
			else if (nbRandom == 4) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre3();
			}
			else if (nbRandom == 5) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre4();
			}
			else if (nbRandom == 6) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre5();
			}
			else if (nbRandom == 7) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre6();
			}
			else if (nbRandom == 8) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre7();
			}
			else if (nbRandom == 9) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre8();
			}
			else if (nbRandom == 10) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre9();
			}
			else if (nbRandom == 11) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre10();
			}
			else if (nbRandom == 12) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre11();
			}
			else if (nbRandom == 13) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre12();
			}
			else if (nbRandom == 14) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre13();
			}
			else if (nbRandom == 15) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre14();
			}
			else if (nbRandom == 16) {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre15();
			}
			else {
				chargeur = *ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeColdArbre16();
			}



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

void BiomeFroid::InitHousesBiomeCold() {
	std::ifstream file("modeles\\Blender data\\BiomeFroid\\BiomeFroid_House.txt");

	if (!file.is_open()) {
		return;
	}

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