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

	//	// ========= A METTRE DANS UNE METHODE ========= //
		const PxU32 shapeCount = pPhysXtriggChangBiome->getNbShapes();
		PxShape* shape[1];
		pPhysXtriggChangBiome->getShapes(shape, shapeCount);
		shape[0]->setFlag(PxShapeFlag::eSIMULATION_SHAPE, false);
		shape[0]->setFlag(PxShapeFlag::eTRIGGER_SHAPE, true);
		// ============================================= //

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);
		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur + 50.0f, yMur, zMur + 50.0f, MoteurWindows::GetInstance().GetDispositif());
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void Biome::InitBiomeCold() {

	// ============================================================================================================================================== TRIGGER CHANGEMENT DE BIOME VERS BIOME CHAUD

	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStatic(TRANSFORM_TRIGGER_BA, X_TRIGGER, Y_TRIGGER, Z_TRIGGER, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		// ========= A METTRE DANS UNE METHODE ========= //
		const PxU32 shapeCount = pPhysXtriggChangBiome->getNbShapes();
		PxShape* shape[1];
		pPhysXtriggChangBiome->getShapes(shape, shapeCount);
		shape[0]->setFlag(PxShapeFlag::eSIMULATION_SHAPE, false);
		shape[0]->setFlag(PxShapeFlag::eTRIGGER_SHAPE, true);
		// ============================================= //

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur + 50.0f, yMur, zMur + 50.0f, MoteurWindows::GetInstance().GetDispositif());
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}

	// ============================================================================================================================================== MUR FIN DE COURSE ( NE RESTERA PAS )

	// Création de l'objet physx
	PxRigidStatic* pPhysXMur = PhysXManager::GetInstance().CreateBoxRigidStatic(transformMur, xMur, yMur, zMur, STypeObject::eRespawnCollader);

	if (pPhysXMur != nullptr) {

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur, yMur, zMur, MoteurWindows::GetInstance().GetDispositif());
		pMeshMur->SetTexture(TextureManager::GetInstance().GetNewTexture(L"Textures/Lignearrivee.dds", MoteurWindows::GetInstance().GetDispositif()));

		// Création du StaticMeshObject
		colliders.push_back(new StaticMeshObject(std::move(pMeshMur), pPhysXMur));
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
			actor != PlanetManager::GetInstance().GetTunnelAB()->GetRigidStatic()	&&	// Pas sur de lui
			/*actor != PlanetManager::GetInstance().GetTunnelBA()->GetRigidStatic() &&*/	
			actor != PhysXManager::GetInstance().GetCameraToRemove()				){	//	FAIRE UNE METHODE POUR AVOIR LE BOOLEEN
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
			actor != PlanetManager::GetInstance().GetTunnelAB()->GetRigidStatic()	/*&&
			actor != PlanetManager::GetInstance().GetTunnelBA()->GetRigidStatic()*/) {	//	FAIRE UNE METHODE POUR AVOIR LE BOOLEEN
			pScene->removeActor(*actor);
		}
	}
}

void Biome::AddStaticActorsToPhysXScene() {
	for (auto& invTrigger : invTriggers) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(invTrigger->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*invTrigger->GetRigidStatic());
		}
	}

	for (auto& visTrigger : visTriggers) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(visTrigger->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*visTrigger->GetRigidStatic());
		}
	}

	for (auto& collider : colliders) {
		if (PhysXManager::GetInstance().isActorInAreaVehicule(collider->GetRigidStatic())) {
			PhysXManager::GetInstance().GetScene()->addActor(*collider->GetRigidStatic());
		}
	}
}

void Biome::Update() {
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