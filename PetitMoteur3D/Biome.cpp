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
	InitTriggBiomeWarmToCold();
	//InitMountaignsBiomeWarm();
	InitTreesBiomeWarm();
	InitBoostsBiomeWarm();
}

void Biome::InitBiomeCold() {
	InitTriggBiomeColdToWarm();
	InitMountaignsBiomeCold();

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

// ============================================================ TRIGGEUR CHANGEMENT DE BIOME =========================================================== //

void Biome::InitTriggBiomeWarmToCold() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStaticTrigger(TRANSFORM_TRIGGER_AB, X_TRIGGER, Y_TRIGGER, Z_TRIGGER, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER); // INUTILE ?
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

void Biome::InitTriggBiomeColdToWarm() {
	PxRigidStatic* pPhysXtriggChangBiome = PhysXManager::GetInstance().CreateBoxRigidStaticTrigger(TRANSFORM_TRIGGER_BA, X_TRIGGER, Y_TRIGGER, Z_TRIGGER, STypeObject::eTriggerChangingBiome);
	if (pPhysXtriggChangBiome != nullptr) {

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXtriggChangBiome);

		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<StormMesh>(X_TRIGGER, Y_TRIGGER, Z_TRIGGER); // INUTILE ?
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysXtriggChangBiome);
		invTriggers.push_back(pObjectMur);
	}
}

// ====================================================================== MOUNTAINS ==================================================================== //

void Biome::InitMountaignsBiomeWarm() {
	ChargeurOBJ chargeurMontagne1;
	chargeurMontagne1.Chargement(ParametresChargement{ "BiomeChaud_Montagne1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne1, PxQuat(0.0f, 0.0f, 0.0f, 1.0f), "BiomeChaud_Montagne1.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeurMontagne2;
	chargeurMontagne2.Chargement(ParametresChargement{ "BiomeChaud_Montagne2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne2, PxQuat(0.0f, 0.0f, 0.0f, 1.0f), "BiomeChaud_Montagne2.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeurMontagne3;
	chargeurMontagne3.Chargement(ParametresChargement{ "BiomeChaud_Montagne3.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne3, PxQuat(0.0f, 0.0f, 0.0f, 1.0f), "BiomeChaud_Montagne3.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);

	ChargeurOBJ chargeurMontagne4;
	chargeurMontagne4.Chargement(ParametresChargement{ "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Montagnes\\" });
	CreateCollidersCookedBlender(chargeurMontagne4, PxQuat(0.0f, 0.0f, 0.0f, 1.0f), "BiomeChaud_Montagne4.obj", ".\\modeles\\BiomeChaud\\Montagnes\\", STypeObject::eHardObject, true);
}

void Biome::InitMountaignsBiomeCold() {
	ChargeurOBJ chargeurMontagne1;
	chargeurMontagne1.Chargement(ParametresChargement{ "montagnesFroid.obj", ".\\modeles\\" });
	CreateCollidersCookedBlender(chargeurMontagne1, PxQuat(0.0f, 0.0f, 0.0f, 1.0f), "montagnesFroid.obj", ".\\modeles\\", STypeObject::eHardObject, false);

	// ... //
}

// ======================================================================== ARBRES ===================================================================== //

void Biome::InitTreesBiomeWarm() {
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.118, -0.0400f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.135, -0.0400f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.153, -0.0550f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.170, -0.0550f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.153, -0.0400f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);

	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.170, -0.0400f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.118, -0.0250f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.128, -0.0200f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.135, -0.0250f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.138, -0.0150f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);

	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.145, -0.0200f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.153, -0.0250f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.155, -0.0150f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.163, -0.0200f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.170, -0.0250f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);

	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.173, -0.0150f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.180, -0.0200f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.190, -0.0000f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.173, -0.0000f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.155, -0.0000f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);

	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.138, -0.0000f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.127, -0.0100f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);
	CreateCollidersPhysXBlender(*ChargeurOBJManager::GetInstance().GetChargeurOBJBiomeChaudArbre1(), PxVec3(1.1f, 4.0f, 1.1f), PxQuat(0.117, -0.0050f, 0.0f, 1.0f), 0.5f, STypeObject::eHardObject, true);

}

// ======================================================================== BOOST ====================================================================== //

void Biome::InitBoostsBiomeWarm() {
	CreateBoost(PxTransform(0.0f, RADIUS_PLANET + 2.0f, 10.0f), true);
}

void Biome::InitBoostsBiomeCold() {

}

// ==================================================================================================================================================== //
// ====================================================================== CREATION ==================================================================== //
// ==================================================================================================================================================== //

void Biome::CreateCollidersCookedBlender(ChargeurOBJ& chargeur, PxQuat quat, std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isInBiomeA) {
	PxTransform newTranform = INIT_TRANSFORM_PLANET;
	newTranform.q *= quat;
	PxRigidStatic* pPhysXOBJ = PhysXManager::GetInstance().CreateStaticWithCooking(newTranform, fileName, filePath, typeObject);

	if (pPhysXOBJ != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysXOBJ); }

		std::unique_ptr<ObjetMesh> pDirectXOBJ = std::make_unique<ObjetMesh>(chargeur);
		pDirectXOBJ->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		colliders.push_back(new StaticMeshObject(std::move(pDirectXOBJ), pPhysXOBJ));
	}
}

void Biome::CreateCollidersPhysXBlender(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, PxReal restitution, STypeObject::Enum typeObject, bool isInBiomeA) {
	//quat.x = quat.x;										// Main droite - Main gauche comme d'hab
	//float save = -quat.y;
	//quat.y = quat.z;										// Main droite - Main gauche comme d'hab
	//quat.z = save;										// Main droite - Main gauche comme d'hab
	quat.x = -quat.x;
	//PxQuat correctionQuat = PxQuat(PxPi / 2, PxVec3(1, 0, 0)); 
	//quat = correctionQuat * quat;
	quat = quat.getNormalized();
	PxVec3 direction = quat.rotate(PxVec3(0, 1, 0));		
	//direction.x = direction.x;
	//float save2 = -direction.y;
	//direction.y = direction.z;
	//direction.z = save2;
	PxTransform transform(direction * RADIUS_PLANET, quat);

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
	}

	if (pPhysX != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pPhysX); }

		std::unique_ptr<ObjetMesh> pMesh = std::make_unique<ObjetMesh>(chargeur);
		pMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

		colliders.push_back(new StaticMeshObject(std::move(pMesh), pPhysX));
	}
}

void Biome::CreateBoost(PxTransform transform, bool isInBiomeA) {
	PxRigidStatic* pBoostPX = PhysXManager::GetInstance().CreateBoxRigidStaticTrigger(transform, X_BOX_TRIGGER, Y_BOX_TRIGGER, Z_BOX_TRIGGER, STypeObject::eTriggerBoost); // (1.0f, 1.0f, 1.0f) sinon petit bug dans le sol

	if (pBoostPX != nullptr) {
		if (isInBiomeA) { PhysXManager::GetInstance().GetScene()->addActor(*pBoostPX); }

		std::unique_ptr<ObjetMesh> pBoostDX = std::make_unique<ObjetMesh>(*ChargeurOBJManager::GetInstance().GetChargeurOBJBoost());
		pBoostDX->UpdateMatScaling(XMMatrixScaling(0.5f, 0.5f, 0.5f));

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