#include "stdafx.h"
#include "Biome.h"

#include <fstream>
#include <sstream>
#include <cstdlib>  
#include <ctime> 

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "TextureManager.h"
#include "ChargeurOBJManager.h"
#include "MoteurWindows.h"

#include "Vache.h"

// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //

void Biome::InitBiomeWarm() {
	InitTriggBiomeWarmToCold();
	//InitMountainsBiomeWarm();
	//InitLavaBiomeWarm();
	//InitWaterZonesBiomeWarm();

	//InitInclinesBiomeWarm();
	//InitHousesBiomeWarm();

	//InitTreesBiomeWarm();
	//InitHerbeBiomeWarm();
	//InitBarriersBiomeWarm();
	//InitHaybalesBiomeWarm();

	//InitBoostsBiomeWarm();
	InitCowsBiomeWarm();
}

void Biome::InitBiomeCold() {
	//InitTriggBiomeColdToWarm();
	//InitMountainsBiomeCold();

	InitHousesBiomeCold();
	InitTreesBiomeCold();
}

// ============================================================ TRIGGEUR CHANGEMENT DE BIOME =========================================================== //

void Biome::InitTriggBiomeWarmToCold() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_AB, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER); // INUTILE ?
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void Biome::InitTriggBiomeColdToWarm() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_BA, PxVec3(X_TRIGGER, Y_TRIGGER, Z_TRIGGER), true, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER); // INUTILE ?
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

// ====================================================================== MOUNTAINS ==================================================================== //

void Biome::InitMountainsBiomeWarm() {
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
	CreateCollidersCookedBlender(chargeurMontagne4,  "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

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

void Biome::InitMountainsBiomeCold() {
	ChargeurOBJ chargeurMontagne1;
	chargeurMontagne1.Chargement(ParametresChargement{ "montagnesFroid.obj", ".\\modeles\\BiomeFroid\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne1, "montagnesFroid.obj", ".\\modeles\\BiomeFroid\\Montagnes\\", STypeObject::eHardObject, false);

	// ... //
}

// ========================================================================= LAVA ======================================================================= //

void Biome::InitLavaBiomeWarm() {
	ChargeurOBJ chargeurLave;
	chargeurLave.Chargement(ParametresChargement{ "BiomeChaud_Lave.obj", ".\\modeles\\BiomeChaud\\" });
	CreateCollidersCookedBlender(chargeurLave, "BiomeChaud_Lave.obj", ".\\modeles\\BiomeChaud\\", STypeObject::eDeadZone, true);
}

// ========================================================================= LACS ======================================================================= //

void Biome::InitWaterZonesBiomeWarm() {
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

// ======================================================================== PENTES ===================================================================== //

void Biome::InitInclinesBiomeWarm() {
	ChargeurOBJ chargeurSaut1;
	chargeurSaut1.Chargement(ParametresChargement{ "BiomeChaud_Saut1.obj", ".\\modeles\\BiomeChaud\\Pentes\\" });
	CreateCollidersCookedBlender(chargeurSaut1, "BiomeChaud_Saut1.obj", ".\\modeles\\BiomeChaud\\Pentes\\", STypeObject::eHardObject, true);
}

// ======================================================================== ARBRES ===================================================================== //

void Biome::InitTreesBiomeCold() {
	auto start = std::chrono::high_resolution_clock::now();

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

	auto end = std::chrono::high_resolution_clock::now(); // Fin de la mesure
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

	std::ofstream logFile("log.txt", std::ios::app);
	logFile << "Temps init arbres : " << duration << " ms\n";
	logFile.close();
}

void Biome::InitTreesBiomeWarm() {
	auto start = std::chrono::high_resolution_clock::now();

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

	auto end = std::chrono::high_resolution_clock::now(); // Fin de la mesure
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

	std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
	logFile << "Temps init arbres chaud : " << duration << " ms\n";
	logFile.close();
}

// ======================================================================= DÉCOS ===================================================================== //

void Biome::InitHerbeBiomeWarm() {
	//for (int i = 0; i < 100000; ++i) {
	//	CreateRandomHerbe();
	//}
}

// ====================================================================== BALLOTS ==================================================================== //

void Biome::InitHaybalesBiomeWarm() {
	auto start = std::chrono::high_resolution_clock::now();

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

	auto end = std::chrono::high_resolution_clock::now(); // Fin de la mesure
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

	std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
	logFile << "Temps init ballots : " << duration << " ms\n";
	logFile.close();
}

// ====================================================================== BARRIERES ==================================================================== //

void Biome::InitBarriersBiomeWarm() {
	std::ifstream file("modeles\\Blender data\\BiomeChaud\\BiomeChaud_Barriere.txt");
	if (!file.is_open()) { return; }
	std::string line;
	while (std::getline(file, line)) {
		std::istringstream lineStream(line);
		float rotX, rotY, rotZ;
		if (lineStream >> rotX >> rotY ) {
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

// ======================================================================== MAISONS ===================================================================== //

void Biome::InitHousesBiomeCold() {
	auto start = std::chrono::high_resolution_clock::now();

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

	auto end = std::chrono::high_resolution_clock::now(); // Fin de la mesure
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

	std::ofstream logFile("logHouseCold.txt", std::ios::app);
	logFile << "Temps init cold houses : " << duration << " ms\n";
	logFile.close();
}

void Biome::InitHousesBiomeWarm() {
	auto start = std::chrono::high_resolution_clock::now();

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

	auto end = std::chrono::high_resolution_clock::now(); // Fin de la mesure
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

	std::ofstream logFile("logHouseCold.txt", std::ios::app);
	logFile << "Temps init cold houses : " << duration << " ms\n";
	logFile.close();
}

// ======================================================================== BOOST ====================================================================== //

void Biome::InitBoostsBiomeWarm() {
	CreateBoost(PxTransform(501.5f, 250.0f, -221.0f), true);
}

void Biome::InitBoostsBiomeCold() {

}

// ====================================================================== ANIMAUX ====================================================================== //

void Biome::InitCowsBiomeWarm() {
	auto start = std::chrono::high_resolution_clock::now();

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

	auto end = std::chrono::high_resolution_clock::now(); // Fin de la mesure
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

	std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
	logFile << "Temps init arbres chaud : " << duration << " ms\n";
	logFile.close();
}

// ==================================================================================================================================================== //
// ====================================================================== CREATION ==================================================================== //
// ==================================================================================================================================================== //

void Biome::CreateCollidersCookedBlender(ChargeurOBJ& chargeur,std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isInBiomeA) {
	PxRigidStatic* pPhysXOBJ = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, false, typeObject);

	if (pPhysXOBJ != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysXOBJ); }

		std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeur);
		pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		colliders.push_back(new StaticMeshObject(std::move(pDirectXOBJ), pPhysXOBJ));
	}
}

void Biome::CreateCollidersPhysXBlenderWithQuat(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom) {

	const PxVec3 centerToPosOBJ = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
	const PxVec3 positionOBJ = centerToPosOBJ * (RADIUS_PLANET + addToRadius);
	const PxQuat rotation = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosOBJ);

	PxTransform transform(positionOBJ, rotation);

	if (needRotationRandom) {	// Rotation aléatoire pour plus de réalisme selon certain cas
		float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * PxPi * 2.0f;
		const PxQuat randomRotation(randomAngle, centerToPosOBJ.getNormalized());
		transform.q = randomRotation * transform.q;
	}

	CreateCollidersPhysXBlenderWithTransform(chargeur, transform, size, restitution, typeObject, isInBiomeA);
}

void Biome::CreateCollidersPhysXBlenderWithTransform(ChargeurOBJ& chargeur, PxTransform transform, PxVec3 size, float restitution, STypeObject::Enum typeObject, bool isInBiomeA) {
	PxRigidStatic* pPhysX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
	if (pPhysX) {
		PxShape* pShapePhysX = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(size.x, size.y, size.z), *PhysXManager::GetInstance().GetMaterial());
		if (pShapePhysX) {
			PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, restitution);
			pShapePhysX->setMaterials(&wallMaterial, 1);
			PxFilterData sphereRigidStaticFilterData;
			sphereRigidStaticFilterData.word0 = typeObject;
			pShapePhysX->setSimulationFilterData(sphereRigidStaticFilterData);
			pPhysX->attachShape(*pShapePhysX);
			pShapePhysX->release();
		}

		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysX); }

		std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur); 
		pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

		colliders.push_back(new StaticMeshObject(std::move(pMesh), pPhysX));
	}
}

void Biome::CreateBackSetBlender(ChargeurOBJ& chargeur, PxVec3 pos) {
	XMMATRIX matTranslation = XMMatrixTranslation(pos.x, pos.y, pos.z);

	std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur);
	pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET*100, RADIUS_PLANET * 100, RADIUS_PLANET * 100));
	pMesh->UpdateMatTranslation(matTranslation);

	backSets.push_back(new DirectXMeshObject(std::move(pMesh)));
}

void Biome::CreateRandomHerbe() {

	std::srand(static_cast<unsigned>(std::time(nullptr)));

	const float theta = acosf(-1.0f + 2.0f * (rand() / static_cast<float>(RAND_MAX)));	// Theta : [0, π]
	const float phi = 2.0f * XM_PI * (rand() / static_cast<float>(RAND_MAX));			// Phi	 : [0, 2π]

	// Conversion en coordonnées cartésiennes
	const float x = RADIUS_PLANET * sinf(theta) * cosf(phi);
	const float y = RADIUS_PLANET * sinf(theta) * sinf(phi);
	const float z = RADIUS_PLANET * cosf(theta);

	CreateBackSetBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeWarmHerbe(),PxVec3(x, y, z));
}

void Biome::CreateBoost(PxTransform transform, bool isInBiomeA) {
	PxRigidStatic* pBoostPX = PhysXManager::GetInstance().CreateBoxRigidStatic(transform, PxVec3(X_BOX_TRIGGER, Y_BOX_TRIGGER, Z_BOX_TRIGGER), true, STypeObject::eTriggerBoost); // (1.0f, 1.0f, 1.0f) sinon petit bug dans le sol

	if (pBoostPX != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pBoostPX); }

		std::unique_ptr<ObjetMesh> pBoostDX = std::make_unique<ObjetMesh>(*ChargeurOBJManager::GetInstance().GetChargeurOBJBoost());
		pBoostDX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

		StaticMeshObject* pBoost = new StaticMeshObject(std::move(pBoostDX), pBoostPX);
		visTriggers.push_back(pBoost);
	}
}

void Biome::CreateCow(PxQuat quat) {

	const PxVec3 centerToPosCow = PhysXManager::GetInstance().GetVecCenterPosOBJWithBlenderQuat(quat);
	const PxVec3 positionCow = centerToPosCow * (RADIUS_PLANET - 2.0f);
	const PxQuat rotationCow = PhysXManager::GetInstance().GetQuaternionWithPos(centerToPosCow);

	Vache* pVache = new Vache(PxTransform(positionCow, rotationCow), true);
	animals.push_back(pVache);
}

// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //

void Biome::SimulateGravity() {
	for (auto& animal : animals) {
		animal->SimulateGravity();
	}
}

void Biome::RemoveAllActorsFromPhysXScene() {
	PxScene* pScene = PhysXManager::GetInstance().GetScene();

	// Faire une méthode pour avoir tous les acteurs dynamiques et statiques
	PxU32 nbActors = pScene->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC);
	std::vector<PxRigidActor*> actors(nbActors);
	pScene->getActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), nbActors);

	for (auto& actor : actors) {
		if (actor != VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()	&&		
			actor != PlanetManager::GetInstance().GetSphere()->GetRigidStatic()		&&		
			actor != PlanetManager::GetInstance().GetMountains()->GetRigidStatic()	&&	
			actor != CameraManager::GetInstance().GetCameraToRemove()				&& 
			actor != SpaceManager::GetInstance().GetStorm()->GetRigidStatic())		{
			pScene->removeActor(*actor);
		}
	}
}

void Biome::AddDynamicsActorsToPhysXScene() {
	for (auto& animal : animals) { 
		PhysXManager::GetInstance().GetScene()->addActor(*animal->GetRigidDynamic()); 
	}
}

void Biome::UpdateStaticActorsFromPhysXScene() {
	RemoveStaticActorsFromPhysXScene();
	AddStaticActorsToPhysXScene();
}

void Biome::RemoveStaticActorsFromPhysXScene() {
	PxScene* pScene = PhysXManager::GetInstance().GetScene();

	// Faire une méthode pour avoir tous les acteurs statiques
	PxU32 nbActors = pScene->getNbActors(PxActorTypeFlag::eRIGID_STATIC);
	std::vector<PxRigidActor*> actors(nbActors);
	pScene->getActors(PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), nbActors);

	for (auto& actor : actors) {
		if (actor != PlanetManager::GetInstance().GetSphere()->GetRigidStatic()		&&
			actor != PlanetManager::GetInstance().GetMountains()->GetRigidStatic()	&&
			actor != SpaceManager::GetInstance().GetStorm()->GetRigidStatic())		{
			pScene->removeActor(*actor);
		}
	}
}

void Biome::AddStaticActorsToPhysXScene() {
	std::for_each(invTriggers.begin(), invTriggers.end(), [](auto& invTrigger) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(invTrigger->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*invTrigger->GetRigidStatic());
		}
		});

	std::for_each(visTriggers.begin(), visTriggers.end(), [](auto& visTrigger) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(visTrigger->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*visTrigger->GetRigidStatic());
		}
	});

	std::for_each(colliders.begin(), colliders.end(), [](auto& collider) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(collider->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*collider->GetRigidStatic());
		}
	});
}

void Biome::Update() {
	for (auto& animal : animals) {
		animal->Update();
	}
}

void Biome::Anime(float tempsEcoule) {
}

void Biome::Draw() {
	for (auto& pCollider : colliders) {
		pCollider->GetMesh()->Draw();
	}

	for (auto& pBackSet : backSets) {
		pBackSet->GetMesh()->Draw();
	}

	for (auto& animal : animals) {
		animal->GetMesh()->Draw();
	}

	for (auto& pVisTrigger : visTriggers) {
		pVisTrigger->GetMesh()->Draw();
	}
}

void Biome::DrawShadowMap(STypeLight::Enum typeLight)
{
	for (auto& pCollider : colliders) {
		pCollider->GetMesh()->DrawShadowMap(typeLight);
	}

	for (auto& animal : animals) {
		animal->GetMesh()->DrawShadowMap(typeLight);
	}

	for (auto& pBackSet : backSets) {
		pBackSet->GetMesh()->DrawShadowMap(typeLight);
	}

	for (auto& pVisTrigger : visTriggers) {
		pVisTrigger->GetMesh()->DrawShadowMap(typeLight);
	}
}

// ==================================================================================================================================================== //
// ====================================================================== CLEANUP ===================================================================== //
// ==================================================================================================================================================== //

void Biome::Cleanup() {
	for (auto& trigger : invTriggers) {
		delete trigger;
		trigger = nullptr;
	}
	invTriggers.clear();

	for (auto& trigger : visTriggers) {
		delete trigger;
		trigger = nullptr;
	}
	visTriggers.clear();

	for (auto& animal : animals) {
		delete animal;
		animal = nullptr;
	}
	animals.clear();

	for (auto& collider : colliders) {
		delete collider;
		collider = nullptr;
	}
	colliders.clear();

	for (auto& backSet : backSets) {
		delete backSet;
		backSet = nullptr;
	}
	backSets.clear();
}









void Biome::RemoveInvTrigger(PxActor* object) {
	//auto it = std::find(invTriggers.begin(), invTriggers.end(), object);
	//if (it != invTriggers.end()) 
	//	invTriggers.erase(it);
}

void Biome::RemoveVisTrigger(PxActor* object) {
	auto it = std::find_if(visTriggers.begin(), visTriggers.end(), [object] (StaticMeshObject* visTrigger) {
				return static_cast<PxActor*>(visTrigger->GetRigidStatic()) == object;
				});

	if (it != visTriggers.end())
		visTriggers.erase(it);
}

//void RemoveAnimal() {}