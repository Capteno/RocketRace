#include "stdafx.h"
#include "PlanetManager.h"

#include <memory>

// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //

void PlanetManager::InitAllObjects() {
	InitSphere();
	InitMountains();

	pBiomeCold->InitBiomeCold();
	pBiomeWarm->InitBiomeWarm();
}

void PlanetManager::InitSphere() {
	// Création de l'objet physx
	PxRigidStatic* pPlanetPX = PhysXManager::GetInstance().CreateSphereRigidStatic(INIT_TRANSFORM_PLANET, RADIUS_PLANET, STypeObject::ePlanet);

	if (pPlanetPX != nullptr) {
		PhysXManager::GetInstance().GetScene()->addActor(*pPlanetPX);

		// ========= A METTRE DANS UNE METHODE ========= //
		const PxU32 shapeCount = pPlanetPX->getNbShapes();
		std::vector<PxShape*> shapes(shapeCount);
		pPlanetPX->getShapes(shapes.data(), shapeCount);
		for (auto& shape : shapes) {
			shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
			shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, false);
		}
		// ============================================= //

		// Création du mesh
		ChargeurOBJ chargeurPlanet;
		chargeurPlanet.Chargement(ParametresChargement{ "planetTextured.obj", ".\\modeles\\" });

		std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet, MoteurWindows::GetInstance().GetDispositif());
		pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 0.1f, RADIUS_PLANET - 0.1f, RADIUS_PLANET - 0.1f));

		// Création du StaticMeshObject
		pSphere = new StaticMeshObject(std::move(pPlanetDX), pPlanetPX);
	}
}

void PlanetManager::InitMountains() {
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
		pMountains = new StaticMeshObject(std::move(pMontagnesDX), pMontagnesPX);
	}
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
	pMountains->GetMesh()->Draw();

	pSphere->GetMesh()->Draw();

	pCurrentBiome->Draw();
}

void PlanetManager::DrawShadowMap() {
	pMountains->GetMesh()->DrawShadowMap();

	pSphere->GetMesh()->DrawShadowMap();

	pCurrentBiome->Draw();
}

// ==================================================================================================================================================== //
// ====================================================================== CLEANUP ===================================================================== //
// ==================================================================================================================================================== //

void PlanetManager::Cleanup() {
	if (pMountains) {
		delete pMountains;
		pMountains = nullptr;
	}
	if (pSphere) {
		delete pSphere;
		pSphere = nullptr;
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