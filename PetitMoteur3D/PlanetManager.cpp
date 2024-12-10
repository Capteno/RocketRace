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
		chargeurPlanet.Chargement(ParametresChargement{ "Planete.obj", ".\\modeles\\Global\\" });

		std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet);
		pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));

		// Création du StaticMeshObject
		pSphere = new StaticMeshObject(std::move(pPlanetDX), pPlanetPX);
	}
}

void PlanetManager::InitMountains() {

	PxRigidStatic* pMontagnesPX = PhysXManager::GetInstance().CreateStaticWithCooking(INIT_TRANSFORM_PLANET, "montagnesTunnels.obj", ".\\modeles\\Global\\ChaineMontagnes\\", true, STypeObject::eHardObject);

	if (pMontagnesPX != nullptr) {
		// Load le .obj 
		ChargeurOBJ chargeurMontagnes;
		chargeurMontagnes.Chargement(ParametresChargement{ "montagnesTunnels.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });

		PhysXManager::GetInstance().GetScene()->addActor(*pMontagnesPX);

		// Création du mesh
		std::unique_ptr<ObjetMesh> pMontagnesDX = std::make_unique<ObjetMesh>(chargeurMontagnes);
		pMontagnesDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET, RADIUS_PLANET, RADIUS_PLANET));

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

void PlanetManager::Update() {
	if (isChangingBiome) {
		UpdateCurrentBiome();								// On inverse les pointeurs du biome courant / autre

		UpdatePhysXActors();								// Mis à jour de tous les actors PhysX

		UpdateSoundsNewBiome();										// Mis à jour des sons/OST du nouveau biome

		SetIsChangingBiome(false);
	}
	else {
		pCurrentBiome->UpdateStaticActorsFromPhysXScene();	// On enlève tous les acteurs du biome que l'on vient de quitter & On ajoute tous les acteurs statics dans le périmètre défini du véhicule au biome courant
	}
	pCurrentBiome->Update();
}

void PlanetManager::UpdateCurrentBiome() {
	Biome* temp = pCurrentBiome;
	pCurrentBiome = pOtherBiome;
	pOtherBiome = temp;
}

void PlanetManager::UpdatePhysXActors() {
	pOtherBiome->RemoveAllActorsFromPhysXScene();			// On enlève tous les acteurs du biome que l'on vient de quitter
	pCurrentBiome->AddDynamicsActorsToPhysXScene();			// On ajoute tous les acteurs dynamiques au biome courant
	pCurrentBiome->AddStaticActorsToPhysXScene();			// On ajoute tous les acteurs statics dans le périmètre défini du véhicule au biome courant

	if (pCurrentBiome->GetAnimals().size() > 0)
		pCurrentBiome->ReplaceAnimals();					// On replace les animals qu'on a envoyé dans l'espace intergalactique (pauvre vache)

	pCurrentBiome->ReplaceBonusMalus();						// On ajoute le nombre de mysterie box que l'on a utilisé la dernière que l'on a été dans le biome	
}

void PlanetManager::UpdateSoundsNewBiome() {
	if (pCurrentBiome == pBiomeWarm) { AudioManager::GetInstance().OnEntryBiomeWarm(); }
	else { AudioManager::GetInstance().OnEntryBiomeCold(); }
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