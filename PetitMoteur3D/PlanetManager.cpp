#include "stdafx.h"
#include "PlanetManager.h"

#include <memory>

// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //

void PlanetManager::InitAllObjects() {
	InitSphere();
	InitMountains();

	pBiomeCold->Init();
	pBiomeWarm->Init();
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
		chargeurPlanet.Chargement(ParametresChargement{ "planetTexturedFlat.obj", ".\\modeles\\Global\\" });

		std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet);
		pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 0.2f, RADIUS_PLANET - 0.2f, RADIUS_PLANET - 0.2f));

		// Création du StaticMeshObject
		pSphere = new StaticMeshObject(std::move(pPlanetDX), pPlanetPX);
	}
}

void PlanetManager::InitMountains() {

	PxRigidStatic* pMontagnesPX = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "montagnesTunnels.obj", ".\\modeles\\Global\\", false, STypeObject::eHardObject);

	if (pMontagnesPX != nullptr) {
		// Load le .obj 
		ChargeurOBJ chargeurMontagnes;
		chargeurMontagnes.Chargement(ParametresChargement{ "montagnesTunnels.obj", ".\\modeles\\Global\\" });

		PhysXManager::GetInstance().GetScene()->addActor(*pMontagnesPX);

		// Création du mesh
		std::unique_ptr<ObjetMesh> pMontagnesDX = std::make_unique<ObjetMesh>(chargeurMontagnes);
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
	if (isChangingBiome) {
		UpdateCurrentBiome();								// On inverse les pointeurs du biome courant / autre

		pOtherBiome->RemoveAllActorsFromPhysXScene();		// On enlève tous les acteurs du biome que l'on vient de quitter
		pCurrentBiome->AddDynamicsActorsToPhysXScene();		// On ajoute tous les acteurs dynamiques au biome courant
		pCurrentBiome->AddStaticActorsToPhysXScene();		// On ajoute tous les acteurs statics dans le périmètre défini du véhicule au biome courant

		pCurrentBiome->ReplaceAnimals();					// On replace les animals qu'on a envoyé dans l'espace intergalactique (pauvre vache)

		pCurrentBiome->AddMysteriesBox();					// On ajoute le nombre de mysterie box que l'on a utilisé la dernière que l'on a été dans le biome	
		pCurrentBiome->RestartNbMysterieBoxTaken();			// On remets le nombre de mysterie box prises à 0

		SetIsChangingBiome(false);
	}
	else {
		pCurrentBiome->UpdateStaticActorsFromPhysXScene();	// On enlève tous les acteurs du biome que l'on vient de quitter & On ajoute tous les acteurs statics dans le périmètre défini du véhicule au biome courant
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

void PlanetManager::DrawShadowMap(STypeLight::Enum typeLight) {
	pMountains->GetMesh()->DrawShadowMap(typeLight);

	pSphere->GetMesh()->DrawShadowMap(typeLight);

	pCurrentBiome->DrawShadowMap(typeLight);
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