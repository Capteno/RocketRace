#include "stdafx.h"
#include "PlanetManager.h"

#include <memory>

// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //

void PlanetManager::InitAllObjects() {
	InitCenterGravity();
	InitSphere();

	InitTunnelAB();
	InitTunnelBA();

	pBiomeCold->InitBiomeCold();
	pBiomeWarm->InitBiomeWarm();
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
		pGravityCenter = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter);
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
		pSphere = new StaticMeshObject(std::move(pPlanetDX), pPlanetPX);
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
		pTunnelAB = new StaticMeshObject(std::move(pMontagnesDX), pMontagnesPX);
	}
}

void PlanetManager::InitTunnelAB() {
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

// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //

void PlanetManager::SimulateGravity() {
	pCurrentBiome->SimulateGravity();
}

void PlanetManager::UpdateCurrentBiome() {
	Biome* temp = pCurrentBiome;
	pCurrentBiome = pOtherBiome;
	pOtherBiome = temp;
}

void PlanetManager::UpdateActorsPhysX() {
	if (isChangingBiome) { // On est en train de changer de biome
		UpdateCurrentBiome();
		pOtherBiome->RemoveAllActorsFromPhysXScene();
		pCurrentBiome->AddDynamicsActorsToPhysXScene();
		pCurrentBiome->AddStaticActorsToPhysXScene();
		SetIsChangingBiome(false);
	}
	else {
		pCurrentBiome->UpdateStaticActorsFromPhysXScene();
	}
}

void PlanetManager::Update() {
	pCurrentBiome->Update();
}

void PlanetManager::Anime(float tempsEcoule) {
	pCurrentBiome->Anime(tempsEcoule);
}

void PlanetManager::Draw() {
	pTunnelAB->GetMesh()->Draw();
	//pTunnelBA->GetMesh()->Draw();

	pSphere->GetMesh()->Draw();

	pGravityCenter->GetMesh()->Draw();

	pCurrentBiome->Draw();
}

// ==================================================================================================================================================== //
// ====================================================================== CLEANUP ===================================================================== //
// ==================================================================================================================================================== //

void PlanetManager::Cleanup() {
	if (pTunnelAB) {
		delete pTunnelAB;
		pTunnelAB = nullptr;
	}
	if (pTunnelBA) {
		delete pTunnelBA;
		pTunnelBA = nullptr;
	}
	if (pSphere) {
		delete pSphere;
		pSphere = nullptr;
	}
	if (pGravityCenter) {
		delete pGravityCenter;
		pGravityCenter = nullptr;
	}
	if (pBiomeWarm) {
		pBiomeWarm->Cleanup();
		delete pBiomeWarm;
		pBiomeWarm = nullptr;
	}
	if (pBiomeCold) {
		pBiomeCold->Cleanup();
		delete pBiomeCold;
		pBiomeCold = nullptr;
	}
}