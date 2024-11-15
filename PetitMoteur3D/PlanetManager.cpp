#include "stdafx.h"
#include "PlanetManager.h"

#include "Dispositif/DispositifD3D11.h"
#include "MoteurWindows.h"
#include "WhenRendSimul.h"
#include <fstream>

#include <memory>

void PlanetManager::InitAllObjects() {
	InitCenterGravity();
	InitSphere();
	InitTunnels();
	InitBiomes();
}

void PlanetManager::InitCenterGravity() {
	// Création de l'objet PhysX
	PxRigidDynamic* pPhysXGravityCenter = PhysXManager::GetInstance().CreateBoxRigidDynamic(INIT_TRANSFORM_PLANET, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, STypeObject::eGravityCenter);

	if (pPhysXGravityCenter != nullptr) {
		pPhysXGravityCenter->setMass(MASS_GRAVITY_CENTER);
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXGravityCenter);

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshCentreGravite = std::make_unique<Box>(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, MoteurWindows::GetInstance().GetDispositif());

		// Création du GameObject
		DynamicMeshObject* pGravityCenterObject = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter, SWhenRendSimul::eAlwaysRendSimul);
		MoteurWindows::GetInstance().GetPlanet()->SetGravityCenter(pGravityCenterObject);
	}
}

void PlanetManager::InitSphere() {
	// Création de l'objet physx
	PxRigidStatic* pPlanetPX = PhysXManager::GetInstance().CreateSphereRigidStatic(INIT_TRANSFORM_PLANET, RADIUS_PLANET, STypeObject::ePlanet);

	if (pPlanetPX != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPlanetPX);

		// Création du mesh
		ChargeurOBJ chargeurPlanet;
		chargeurPlanet.Chargement(ParametresChargement{ "planet.obj", ".\\modeles\\" });

		std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet, MoteurWindows::GetInstance().GetDispositif());
		pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		MoteurWindows::GetInstance().GetPlanet()->SetSphere(new StaticMeshObject(std::move(pPlanetDX), pPlanetPX, SWhenRendSimul::eAlwaysRendSimul));
	}
}

void PlanetManager::InitTunnelAB() {
	//Create the PhysX rigid static object with mesh geometry
	PxRigidStatic* pPhysXTunnel = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_TUNNEL, "tunnel.obj", ".\\modeles\\", STypeObject::eHardObject);

	if (pPhysXTunnel != nullptr) {
		// Load le .obj du tunnel
		ChargeurOBJ chargeurTunnel;
		chargeurTunnel.Chargement(ParametresChargement{ "tunnel.obj", ".\\modeles\\" , false, false });

		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXTunnel);

		// Création du mesh
		std::unique_ptr<ObjetMesh> pTunnelDX = std::make_unique<ObjetMesh>(chargeurTunnel, MoteurWindows::GetInstance().GetDispositif());
		pTunnelDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		MoteurWindows::GetInstance().GetPlanet()->SetTunnelAB(new StaticMeshObject(std::move(pTunnelDX), pPhysXTunnel, SWhenRendSimul::eAlwaysRendSimul));
	}
}

void PlanetManager::InitTunnelBA() {

}

void PlanetManager::InitTunnels() {
	InitTunnelAB();
	InitTunnelBA();
}

void PlanetManager::InitBiomeA() {

	// ============================================================================================================================================== MUR FIN DE COURSE ( NE RESTERA PAS )

	// Constantes pour le mur
	const PxTransform transformMur(PxVec3(0.0f, 515.0f, -150.0f));
	const float xMur = 15.0f;
	const float yMur = 50.0f;
	const float zMur = 3.0f;

	// Création de l'objet physx
	PxRigidStatic* pPhysXMur = PhysXManager::GetInstance().CreateBoxRigidStatic(transformMur, xMur, yMur, zMur, STypeObject::eRespawnCollader);

	if (pPhysXMur != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXMur);

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur, yMur, zMur, MoteurWindows::GetInstance().GetDispositif());
		//pMeshMur->SetTexture(texturesManager.GetNewTexture(L"Textures/Lignearrivee.dds", MoteurWindows::GetInstance().GetDispositif()));

		// Création du StaticMeshObject
		StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshMur), pPhysXMur, SWhenRendSimul::eRendSimulBiomeA);
		MoteurWindows::GetInstance().GetPlanet()->GetBiomeWarm()->AddCollider(pObjectMur);
	}

	// ============================================================================================================================================== TRIGGER A TO B

	const PxTransform transformTrigger(PxVec3(0.0f, 515.0f, 25.0f));

	// Création de l'objet physx
	PxRigidStatic* pPhysTrigg = PhysXManager::GetInstance().CreateBoxRigidStatic(transformTrigger, xMur, yMur - 25.0f, zMur, STypeObject::eTriggBiomeAtoB);

	if (pPhysTrigg != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysTrigg);

		// Création du StaticMeshObject
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysTrigg, SWhenRendSimul::eRendSimulBiomeA); // A Mettre en always
		MoteurWindows::GetInstance().GetPlanet()->GetBiomeWarm()->AddInvTrigger(pObjectMur);
	}
}

void PlanetManager::InitBiomeB() {

	// ============================================================================================================================================== MUR TEST ( NE RESTERA PAS )

	// Constantes pour le mur
	const PxTransform transformMur(PxVec3(0.0f, 515.0f, 150.0f));
	const float xMur = 15.0f;
	const float yMur = 50.0f;
	const float zMur = 3.0f;

	// Création de l'objet physx
	PxRigidStatic* pPhysXMur = PhysXManager::GetInstance().CreateBoxRigidStatic(transformMur, xMur, yMur, zMur, STypeObject::eHardObject);

	if (pPhysXMur != nullptr) {

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur, yMur, zMur, MoteurWindows::GetInstance().GetDispositif());
		//pMeshMur->SetTexture(texturesManager.GetNewTexture(L"Textures/Lignearrivee.dds", MoteurWindows::GetInstance().GetDispositif()));

		// Création du StaticMeshObject
		StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshMur), pPhysXMur, SWhenRendSimul::eRendSimulBiomeB);
		MoteurWindows::GetInstance().GetPlanet()->GetBiomeCold()->AddCollider(pObjectMur);
	}

	// ============================================================================================================================================== TRIGGER B TO A 

	const PxTransform transformTrigger(PxVec3(0.0f, 515.0f, -25.0f));

	// Création de l'objet physx
	PxRigidStatic* pPhysTrigg = PhysXManager::GetInstance().CreateBoxRigidStatic(transformTrigger, xMur, yMur - 25.0f, zMur, STypeObject::eTriggBiomeBtoA);

	if (pPhysTrigg != nullptr) {

		// Création du StaticMeshObject
		PhysXStaticObject* pObjectMur = new PhysXStaticObject(pPhysTrigg, SWhenRendSimul::eRendSimulBiomeB);  // A Mettre en always
		MoteurWindows::GetInstance().GetPlanet()->GetBiomeCold()->AddInvTrigger(pObjectMur);
	}
}

void PlanetManager::InitBiomes() {
	InitBiomeA();
	InitBiomeB();
}

void PlanetManager::ReloadObjects(bool isAtoB) {

	// ===
	// Clear scene PhysX
	// ===

	PxU32 nbActors = PhysXManager::GetInstance().GetScene()->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC);
	std::vector<PxRigidActor*> actors(nbActors);
	PhysXManager::GetInstance().GetScene()->getActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), nbActors);

	std::vector<PxRigidActor*> actorToRemove;

	for (int i = 0; i < nbActors; ++i) {

		PxShape* shapes[10];
		int nbShapes = actors[i]->getShapes(shapes, 10);
		for (int j = 0; j < nbShapes; ++j) {
			PxFilterData filterData = shapes[j]->getSimulationFilterData();
			if (filterData.word0 != STypeObject::eCamera) { // On veut pas suppr la caméra


				PxRigidDynamic* dynamicActor = actors[i]->is<PxRigidDynamic>();
				if (dynamicActor != nullptr) {

					bool isActorInDynAlwaysSimul = false;

					for (auto& dynamicObject : PhysXManager::GetInstance().GetDynamicAlwaysSimulated()) {
						if (dynamicObject->GetRigidDynamic() == dynamicActor) {
							isActorInDynAlwaysSimul = true;
							break;
						}
					}

					if (!isActorInDynAlwaysSimul) {
						actorToRemove.push_back(dynamicActor);
					}
				}

				PxRigidStatic* staticActor = actors[i]->is<PxRigidStatic>();
				if (staticActor != nullptr) {

					bool isActorInStatAlwaysSimul = false;

					for (auto& staticObject : PhysXManager::GetInstance().GetStaticAlwaysSimulated()) {
						if (staticObject->GetRigidStatic() == staticActor) {
							isActorInStatAlwaysSimul = true;
							break;
						}
					}

					if (!isActorInStatAlwaysSimul) {
						actorToRemove.push_back(staticActor);
					}
				}
			}
		}
	}

	// ===
	// Clear les actors dynamiques & physique du PhysXManager 
	// ===

	PhysXManager::GetInstance().GetDynamicCurrentBiome().clear();
	PhysXManager::GetInstance().GetStaticCurrentBiome().clear();

	// ===
	// Clear les objets du RenderManager 
	// ===

	RenderManager::GetInstance().GetMeshCurrentBiome().clear();

	std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
	logFile << "\n ==================================================================================" << "\n"
			<< " ============================= SUPPR ================================================"
			<< "\n ==================================================================================" << "\n";
	logFile.close();

	logFile << "Taille mesh current biome : " << RenderManager::GetInstance().GetMeshCurrentBiome().size() << "\n";
	logFile.close();

	const Biome* biomeToLoadObjects = ( isAtoB == true ? MoteurWindows::GetInstance().GetPlanet()->GetBiomeCold() : MoteurWindows::GetInstance().GetPlanet()->GetBiomeWarm());

	// ===
	// Ajouter les actors à la scène physx 
	// ===

	std::vector<PxRigidActor*> actorToAdd;

	for (auto& invTrigger : biomeToLoadObjects->GetInvTriggers()) {
		actorToAdd.push_back(invTrigger->GetRigidStatic());
	}

	for (auto& visTrigger : biomeToLoadObjects->GetVisTriggers()) {
		actorToAdd.push_back(visTrigger->GetRigidStatic());
	}

	//for (auto& animal : biomeToLoadObjects->GetAnimals()) {
	//		actorToAdd.push_back(visTrigger->GetRigidDynamic());
	//}

	for (auto& collider : biomeToLoadObjects->GetColliders()) {
		actorToAdd.push_back(collider->GetRigidStatic());
	}

	PhysXManager::GetInstance().ChangingBiome(actorToRemove, actorToAdd);

	// ===
	// Ajouter les objets dynamiques & physique au PhysXManager 
	// ===

	for (auto& invTrigger : biomeToLoadObjects->GetInvTriggers()) {
		PhysXManager::GetInstance().AddStaticCurrentBiome(invTrigger);
	}

	for (auto& visTrigger : biomeToLoadObjects->GetVisTriggers()) {
		PhysXManager::GetInstance().AddStaticCurrentBiome(visTrigger);
	}

	//for (auto& animal : biomeToLoadObjects->GetAnimals()) {
	//PhysXManager::GetInstance().AddDynamicCurrentBiome(animal);
	//}

	for (auto& collider : biomeToLoadObjects->GetColliders()) {
		PhysXManager::GetInstance().AddStaticCurrentBiome(collider);
	}

	// ===
	// Ajouter les objets au RenderManager 
	// ===

	for (auto& visTrigger : biomeToLoadObjects->GetVisTriggers()) {
		RenderManager::GetInstance().AddMeshCurrentBiome(visTrigger);
	}

	//for (auto& animal : biomeToLoadObjects->GetAnimals()) {
	//	RenderManager::GetInstance().AddMeshCurrentBiome(animal);
	//}

	for (auto& collider : biomeToLoadObjects->GetColliders()) {
		RenderManager::GetInstance().AddMeshCurrentBiome(collider);
	}

	for (auto& backSet : biomeToLoadObjects->GetBackSets()) {
		RenderManager::GetInstance().AddMeshCurrentBiome(backSet);
	}

	logFile << "\n ==================================================================================" << "\n"
			<< " ============================= ADD ================================================"
			<< "\n ==================================================================================" << "\n";
	logFile.close();

	logFile << "Taille mesh current biome : " << RenderManager::GetInstance().GetMeshCurrentBiome().size() << "\n";
	logFile.close();
}