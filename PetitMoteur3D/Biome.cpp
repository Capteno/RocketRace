#include "stdafx.h"
#include "Biome.h"
#include "PhysXManager.h"
#include "PlanetManager.h"
#include "TextureManager.h"
#include "MoteurWindows.h"

// Constantes pour le mur ( à enlever plus tard)
const PxTransform transformMur(PxVec3(0.0f, -515.0f, 0.0f));
const PxTransform transformTriggAtoB(PxVec3(0.0f, 175.0f, 467.0f),	 PxQuat(45 * PxPi / 2, PxVec3(1, 0, 0)));
const PxTransform transformTriggBtoA(PxVec3(0.0f, -138.0f, -480.0f), PxQuat(45 * PxPi / 2, PxVec3(1, 0, 0)));

const float xMur = 100.0f;
const float yMur = 50.0f;
const float zMur = 0.1f;

void Biome::InitBiomeWarm() {

	// ============================================================================================================================================== TRIGGER CHANGEMENT DE BIOME VERS BIOME CHAUD

	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_AB, X_TRIGGER, Y_TRIGGER, Z_TRIGGER, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		// ========= A METTRE DANS UNE METHODE ========= //
		const PxU32 shapeCount = pPhysXtriggChangBiome->getNbShapes();
		std::vector<PxShape*> shapes(shapeCount);
		pPhysXtriggChangBiome->getShapes(shapes.data(), shapeCount);
		for (auto& shape : shapes) {
			shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, false);
			shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, true);
		}
		// ============================================= //

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(xMur + 50.0f, yMur, zMur + 50.0f, MoteurWindows::GetInstance().GetDispositif());
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}


	// ============================ Lightning Bolt Boost
	PxRigidStatic* pBoostPX = PhysXManager::GetInstance().CreateBoxRigidStatic(PxTransform(0.0f, RADIUS_PLANET + 2.0f, 10.0f), 1.0f, 1.0f, 1.0f, STypeObject::eTriggerBoost); // (1.0f, 1.0f, 1.0f) sinon petit bug

	if (pBoostPX != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pBoostPX);

		// ========= A METTRE DANS UNE METHODE ========= //
		const PxU32 shapeCount = pBoostPX->getNbShapes();
		std::vector<PxShape*> shapes(shapeCount);
		pBoostPX->getShapes(shapes.data(), shapeCount);
		for (auto& shape : shapes) {
			shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, false);
			shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, true);
		}
		// ============================================= //

		// Load le .obj 
		ChargeurOBJ chargeurBoost;
		chargeurBoost.Chargement(ParametresChargement{ "bolt.obj", ".\\modeles\\" });

		// Création du mesh
		std::unique_ptr<ObjetMesh> pBoostDX = std::make_unique<ObjetMesh>(chargeurBoost, MoteurWindows::GetInstance().GetDispositif());
		pBoostDX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

		// Création du StaticMeshObject
		StaticMeshObject* pBoost = new StaticMeshObject(std::move(pBoostDX), pBoostPX);
		visTriggers.push_back(pBoost);
	}
}

void Biome::InitBiomeCold() {

	// ============================================================================================================================================== TRIGGER CHANGEMENT DE BIOME VERS BIOME CHAUD

	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_BA, X_TRIGGER, Y_TRIGGER, Z_TRIGGER, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		// ========= A METTRE DANS UNE METHODE ========= //
		const PxU32 shapeCount = pPhysXtriggChangBiome->getNbShapes();
		std::vector<PxShape*> shapes(shapeCount);
		pPhysXtriggChangBiome->getShapes(shapes.data(), shapeCount);
		for (auto& shape : shapes) {
			shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, false);
			shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, true);
		}
		// ============================================= //

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(xMur + 50.0f, yMur, zMur + 50.0f, MoteurWindows::GetInstance().GetDispositif());
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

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
			actor != PhysXManager::GetInstance().GetCameraToRemove()				&& 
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