#include "stdafx.h"
#include "Biome.h"
#include "PhysXManager.h"
#include "PlanetManager.h"
#include "TextureManager.h"
#include "ChargeurOBJManager.h"
#include "MoteurWindows.h"

// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //

void Biome::InitBiomeWarm() {
	InitTriggBiomeAtoB();
	InitMountaignsBiomeA();
	InitBoostsBiomeA();

	ChargeurOBJ chargeurMontagnes;
	chargeurMontagnes.Chargement(ParametresChargement{ "arbreTest.obj", ".\\modeles\\" });

	PxRigidStatic* pMontagnesPX = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "arbreTest.obj", ".\\modeles\\", STypeObject::eHardObject);

	if (pMontagnesPX != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pMontagnesPX);

		// Création du mesh
		std::unique_ptr<ObjetMesh> pMontagnesDX = std::make_unique<ObjetMesh>(chargeurMontagnes);
		pMontagnesDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		colliders.push_back(new StaticMeshObject(std::move(pMontagnesDX), pMontagnesPX));
	}
}

void Biome::InitBiomeCold() {
	InitTriggBiomeBtoA();

	// ========================= Montagnes Froid
	PxRigidStatic* pMontagnesFroidPX = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "montagnesFroid.obj", ".\\modeles\\", STypeObject::eHardObject);

	if (pMontagnesFroidPX != nullptr) {
		// Load le .obj 
		ChargeurOBJ chargeurMontagnesFroid;
		chargeurMontagnesFroid.Chargement(ParametresChargement{ "montagnesFroid.obj", ".\\modeles\\" });

		// Création du mesh
		std::unique_ptr<ObjetMesh> pMontagnesFroidDX = std::make_unique<ObjetMesh>(chargeurMontagnesFroid);
		pMontagnesFroidDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		StaticMeshObject* pMountains = new StaticMeshObject(std::move(pMontagnesFroidDX), pMontagnesFroidPX);
		colliders.push_back(pMountains);
	}

	// ========================= Sapin Froid
	PxRigidStatic* pSapinFroidPX = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "SapinFroid.obj", ".\\modeles\\", STypeObject::eHardObject);

	if (pSapinFroidPX != nullptr) {
		// Création du mesh
		std::unique_ptr<ObjetMesh> pSapinFroidDX = std::make_unique<ObjetMesh>(*ChargeurOBJManager::GetInstance().GetChargeurOBJSapinFroid());
		pSapinFroidDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		StaticMeshObject* pSapin = new StaticMeshObject(std::move(pSapinFroidDX), pSapinFroidPX);
		colliders.push_back(pSapin);
	}

}

void Biome::InitTriggBiomeAtoB() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStaticTrigger(TRANSFORM_TRIGGER_AB, X_TRIGGER, Y_TRIGGER, Z_TRIGGER, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER);
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void Biome::InitTriggBiomeBtoA() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStaticTrigger(TRANSFORM_TRIGGER_BA, X_TRIGGER, Y_TRIGGER, Z_TRIGGER, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER);
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void Biome::InitBoostsBiomeA() {
	CreateBoost(PxTransform(0.0f, RADIUS_PLANET + 2.0f, 10.0f), true);
}

void Biome::InitBoostsBiomeB() {

}

void Biome::InitMountaignsBiomeA() {
	CreatePrePlacedBlenderOBJ("BiomeChaud_Montagne1.obj", ".\\modeles\\", STypeObject::eHardObject);
	CreatePrePlacedBlenderOBJ("BiomeChaud_Montagne2.obj", ".\\modeles\\", STypeObject::eHardObject);
	CreatePrePlacedBlenderOBJ("BiomeChaud_Montagne3.obj", ".\\modeles\\", STypeObject::eHardObject);
}

// ==================================================================================================================================================== //
// ====================================================================== CREATION ==================================================================== //
// ==================================================================================================================================================== //

void Biome::CreatePrePlacedBlenderOBJ(std::string fileName, std::string filePath, STypeObject::Enum typeObject) {
	ChargeurOBJ chargeur;
	chargeur.Chargement(ParametresChargement{ fileName, filePath });

	PxRigidStatic* pPhysXOBJ = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, fileName, filePath, typeObject);

	if (pPhysXOBJ != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXOBJ);

		std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeur);
		pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		colliders.push_back(new StaticMeshObject(std::move(pDirectXOBJ), pPhysXOBJ));
	}
}

void Biome::CreateBoost(PxTransform transform, bool isInBiomeA) {
	PxRigidStatic* pBoostPX = PhysXManager::GetInstance().CreateBoxRigidStaticTrigger(transform, X_BOX_TRIGGER, Y_BOX_TRIGGER, Z_BOX_TRIGGER, STypeObject::eTriggerBoost); // (1.0f, 1.0f, 1.0f) sinon petit bug dans le sol

	if (pBoostPX != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pBoostPX); }

		// Création du mesh
		std::unique_ptr<ObjetMesh> pBoostDX = std::make_unique<ObjetMesh>(*ChargeurOBJManager::GetInstance().GetChargeurOBJBoost());
		pBoostDX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

		// Création du StaticMeshObject
		StaticMeshObject* pBoost = new StaticMeshObject(std::move(pBoostDX), pBoostPX);
		visTriggers.push_back(pBoost);
	}
}

// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //

void Biome::SimulateGravity() {
	// Simuler la gravité pour les game objects dynamiques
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
	//for (auto& animal : animals) { PhysXManager::GetInstance().GetScene()->addActor(*animal->GetRigidDynamic()); }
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
	// Update des animaux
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

	for (auto& pVisTrigger : visTriggers) {
		pVisTrigger->GetMesh()->Draw();
	}
}

void Biome::DrawShadowMap()
{
	for (auto& pCollider : colliders) {
		pCollider->GetMesh()->DrawShadowMap();
	}

	for (auto& pBackSet : backSets) {
		pBackSet->GetMesh()->DrawShadowMap();
	}

	for (auto& pVisTrigger : visTriggers) {
		pVisTrigger->GetMesh()->DrawShadowMap();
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

	// for (auto& animal : animals) {
	//     delete animal;
	//	   animal = nullptr;
	// }
	// animals.clear();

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