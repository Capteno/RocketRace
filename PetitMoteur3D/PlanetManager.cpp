#include "stdafx.h"
#include "PlanetManager.h"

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
		pGravityCenter = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter, SWhenRendSimul::eAlwaysRendSimul);

	}
}

void PlanetManager::InitSphere() {
	// Création de l'objet physx
	PxRigidStatic* pPlanetPX = PhysXManager::GetInstance().CreateSphereRigidStatic(INIT_TRANSFORM_PLANET, RADIUS_PLANET, STypeObject::ePlanet);

	if (pPlanetPX != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPlanetPX);

		// Création du mesh
		ChargeurOBJ chargeurPlanet;
		chargeurPlanet.Chargement(ParametresChargement{ "planetTextured.obj", ".\\modeles\\" });

		std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet, MoteurWindows::GetInstance().GetDispositif());
		pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		pSphere = new StaticMeshObject(std::move(pPlanetDX), pPlanetPX, SWhenRendSimul::eAlwaysRendSimul);
	}


	//==================Montagnes=======================
	// Load le .obj 
	ChargeurOBJ chargeurMontagnes;
	chargeurMontagnes.Chargement(ParametresChargement{ "montagnesTunnels.obj", ".\\modeles\\" });

	PxRigidStatic* pMontagnesPX = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "montagnesTunnels.obj", ".\\modeles\\", STypeObject::eHardObject);

	if (pMontagnesPX != nullptr) {
		// Load le .obj 
		ChargeurOBJ chargeurMontagnes;
		chargeurMontagnes.Chargement(ParametresChargement{ "montagnesTunnels.obj", ".\\modeles\\" });

		PhysXManager::GetInstance().GetScene()->addActor(*pMontagnesPX);

		// Création du mesh
		std::unique_ptr<ObjetMesh> pMontagnesDX = std::make_unique<ObjetMesh>(chargeurMontagnes, MoteurWindows::GetInstance().GetDispositif());
		pMontagnesDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		pTunnelAB = new StaticMeshObject(std::move(pMontagnesDX), pMontagnesPX, SWhenRendSimul::eAlwaysRendSimul);
	}
}

void PlanetManager::InitTunnelAB() {
	//================== Mur test colision camera cook =======================
	// Load le .obj 
	ChargeurOBJ chargeurMur;
	chargeurMur.Chargement(ParametresChargement{ "cubeTestCook.obj", ".\\modeles\\" });

	PxRigidStatic* pMurPX = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "cubeTestCook.obj", ".\\modeles\\", STypeObject::eHardObject);

	if (pMurPX != nullptr) {
		// Load le .obj 
		ChargeurOBJ chargeurMur;
		chargeurMur.Chargement(ParametresChargement{ "cubeTestCook.obj", ".\\modeles\\" });

		PhysXManager::GetInstance().GetScene()->addActor(*pMurPX);

		// Création du mesh
		std::unique_ptr<ObjetMesh> pMurDX = std::make_unique<ObjetMesh>(chargeurMur, MoteurWindows::GetInstance().GetDispositif());
		pMurDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		pTunnelAB = new StaticMeshObject(std::move(pMurDX), pMurPX, SWhenRendSimul::eAlwaysRendSimul);
	}

	////Create the PhysX rigid static object with mesh geometry
	//PxRigidStatic* pPhysXTunnel = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_TUNNEL, "tunnel.obj", ".\\modeles\\", STypeObject::eHardObject);

	//if (pPhysXTunnel != nullptr) {
	//	// Load le .obj du tunnel
	//	ChargeurOBJ chargeurTunnel;
	//	chargeurTunnel.Chargement(ParametresChargement{ "tunnel.obj", ".\\modeles\\" , false, false });

	//	PhysXManager::GetInstance().GetScene()->addActor(*pPhysXTunnel);

	//	// Création du mesh
	//	std::unique_ptr<ObjetMesh> pTunnelDX = std::make_unique<ObjetMesh>(chargeurTunnel, MoteurWindows::GetInstance().GetDispositif());
	//	pTunnelDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

	//	// Création du StaticMeshObject
	//	MoteurWindows::GetInstance().GetPlanet()->SetTunnelAB(new StaticMeshObject(std::move(pTunnelDX), pPhysXTunnel, SWhenRendSimul::eAlwaysRendSimul));
	//}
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
	const PxTransform transformMur(PxVec3(0.0f, -515.0f, 0.0f));
	const PxTransform transformMurTest(PxVec3(0.0f, 515.0f, -125.0f));
	const float xMur = 100.0f;
	const float yMur = 50.0f;
	const float zMur = 10.0f;

	// Création de l'objet physx
	PxRigidStatic* pPhysXMur = PhysXManager::GetInstance().CreateBoxRigidStatic(transformMur, xMur, yMur, zMur, STypeObject::eRespawnCollader);

	if (pPhysXMur != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXMur);

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur, yMur, zMur, MoteurWindows::GetInstance().GetDispositif());
		pMeshMur->SetTexture(TextureManager::GetInstance().GetNewTexture(L"Textures/Lignearrivee.dds", MoteurWindows::GetInstance().GetDispositif()));

		// Création du StaticMeshObject
		StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshMur), pPhysXMur, SWhenRendSimul::eRendSimulBiomeA);
		pBiomeWarm->AddCollider(pObjectMur);
	}

	// ============================================================================================================================================== MUR TEST ( NE RESTERA PAS )

	//// Création de l'objet physx
	//PxRigidStatic* pPhysXMurTest = PhysXManager::GetInstance().CreateBoxRigidStatic(transformMurTest, xMur + 50.0f, yMur, zMur +50.0f, STypeObject::eHardObject);

	//if (pPhysXMurTest != nullptr) {
	//	PhysXManager::GetInstance().GetScene()->addActor(*pPhysXMurTest);

	//	// Création du mesh
	//	std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Box>(xMur + 50.0f, yMur, zMur + 50.0f, MoteurWindows::GetInstance().GetDispositif());
	//	pMeshMur->SetTexture(TextureManager::GetInstance().GetNewTexture(L"Textures/Lignearrivee.dds", MoteurWindows::GetInstance().GetDispositif()));

	//	// Création du StaticMeshObject
	//	StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshMur), pPhysXMurTest, SWhenRendSimul::eRendSimulBiomeA);
	//	pPlanet->GetBiomeWarm()->AddCollider(pObjectMur);
	//}
}

void PlanetManager::InitBiomeB() {

}

void PlanetManager::InitBiomes() {
	InitBiomeA();
	InitBiomeB();
}

void PlanetManager::ReloadObjects(bool isAtoB) {

	std::vector<PxRigidActor*> actorsToRemove = GetPhysXActorsToRemove();	// On récupère les actors à remove de la scène PhysX

	PhysXManager::GetInstance().GetDynamicCurrentBiome().clear();			// On clear les objets dynamiques du biome actuel car on ne veut plus les simuler
	PhysXManager::GetInstance().GetStaticCurrentBiome().clear();			// On clear les objets statiques du biome actuel car on ne veut plus les simuler

	RenderManager::GetInstance().GetMeshCurrentBiome().clear();				// On clear les meshs du biome actuel car on ne veut plus les rendre

	const Biome* biomeToLoadObjects = ( isAtoB == true													// Est-ce que l'on passe du biome A au biome B ?
										? pBiomeCold				// Oui alors on va charger les objets du biome B
										: pBiomeWarm);				// Non alors on va charger les objets du biome A
	
	std::vector<PxRigidActor*> actorsToAdd = GetPhysXActorsTAdd(biomeToLoadObjects);	// On récupère les actors à ajouter à la scène PhysX

	PhysXManager::GetInstance().ChangingBiome(actorsToRemove, actorsToAdd);	// On avertie le PhysXManager qu'on a changé de biome pour qu'il modifie les actors de PhysX

	AddPhysXObjectToManager(biomeToLoadObjects);							// On ajoute les objets PhysX au manager
	AddMeshObjectToManager(biomeToLoadObjects);								// On ajoute les objets Mesh au manager
}

std::vector<PxRigidActor*> PlanetManager::GetPhysXActorsToRemove() {
	PxU32 nbActors = PhysXManager::GetInstance().GetScene()->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC);
	std::vector<PxRigidActor*> actors(nbActors);
	PhysXManager::GetInstance().GetScene()->getActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), nbActors);

	std::vector<PxRigidActor*> actorToRemove;

	for (int i = 0; i < nbActors; ++i) {
		if (actors[i] != PhysXManager::GetInstance().GetCameraToRemove()) { // On ne veut pas supprimer la physx de la caméra actuelle
			CheckIfRemovingDynamic(actors[i], actorToRemove);
			CheckIfRemovingStatic(actors[i], actorToRemove);
		}
	}
	return actorToRemove;
}

void PlanetManager::CheckIfRemovingDynamic(PxRigidActor* actor, std::vector<PxRigidActor*>& actorToRemove) {

	PxRigidDynamic* dynamicActor = actor->is<PxRigidDynamic>();

	if (dynamicActor != nullptr) {
		bool isActorInDynAlwaysSimul = false;

		for (auto& dynamicObject : PhysXManager::GetInstance().GetDynamicAlwaysSimulated()) {
			if (dynamicObject->GetRigidDynamic() == dynamicActor) {
				isActorInDynAlwaysSimul = true;
				break;
			}
		}

		if (!isActorInDynAlwaysSimul) { // Si l'actor n'est pas un actor qu'on doit tout le temps simulé on veut le remove
			actorToRemove.push_back(dynamicActor);
		}
	}
}

void PlanetManager::CheckIfRemovingStatic(PxRigidActor* actor, std::vector<PxRigidActor*>& actorToRemove) {

	PxRigidStatic* staticActor = actor->is<PxRigidStatic>();

	if (staticActor != nullptr) {
		bool isActorInStatAlwaysSimul = false;

		for (auto& staticObject : PhysXManager::GetInstance().GetStaticAlwaysSimulated()) {
			if (staticObject->GetRigidStatic() == staticActor) {
				isActorInStatAlwaysSimul = true;
				break;
			}
		}

		if (!isActorInStatAlwaysSimul) { // Si l'actor n'est pas un actor qu'on doit tout le temps simulé on veut le remove
			actorToRemove.push_back(staticActor);
		}
	}
}

std::vector<PxRigidActor*> PlanetManager::GetPhysXActorsTAdd(const Biome* biomeToLoadObjects) {
	std::vector<PxRigidActor*> actorsToAdd;

	for (auto& invTrigger : biomeToLoadObjects->GetInvTriggers()) { actorsToAdd.push_back(invTrigger->GetRigidStatic()); }
	for (auto& visTrigger : biomeToLoadObjects->GetVisTriggers()) { actorsToAdd.push_back(visTrigger->GetRigidStatic()); }
	//for (auto& animal : biomeToLoadObjects->GetAnimals()) { actorToAdd.push_back(visTrigger->GetRigidDynamic()); }
	for (auto& collider : biomeToLoadObjects->GetColliders()) { actorsToAdd.push_back(collider->GetRigidStatic()); }

	return actorsToAdd;
}

void PlanetManager::AddPhysXObjectToManager(const Biome* biomeToLoadObjects) {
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
}

void PlanetManager::AddMeshObjectToManager(const Biome* biomeToLoadObjects) {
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
}