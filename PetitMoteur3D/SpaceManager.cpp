#include "stdafx.h"

#include "PlanetManager.h"
#include "MoteurWindows.h"
#include "SpaceManager.h"


// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //


void SpaceManager::Init() {
	InitSkybox();
	pVehicle = VehicleManager::GetInstance().GetVehicle();
	PlanetManager::GetInstance().InitAllObjects();
}

void SpaceManager::InitSkybox() {

	// Création du mesh
	auto pSkybox = std::make_unique<Skybox>(20.0f, 20.0f, 20.0f, MoteurWindows::GetInstance().GetDispositif());
	pSkybox->SetTexture(TextureManager::GetInstance().GetNewTextureCubeMap(L"Textures/skymap2.dds", MoteurWindows::GetInstance().GetDispositif())); // RENOMMER GetNewTextureCubeMap

	// Création de l'objet DirectXMeshObject
	pObjectSkybox = new DirectXMeshObject(std::move(pSkybox));
}

// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //

void SpaceManager::SimulateGravity() {
	pVehicle->SimulateGravity();
	PlanetManager::GetInstance().SimulateGravity();
}

void SpaceManager::Update() {
	pVehicle->Update();
	PlanetManager::GetInstance().Update();
}

void SpaceManager::UpdateActorsPhysX() {
	PlanetManager::GetInstance().UpdateActorsPhysX();
}

void SpaceManager::Anime(float tempsEcoule) {
	PlanetManager::GetInstance().Anime(tempsEcoule);
}

void SpaceManager::Draw() {
	pObjectSkybox->GetMesh()->Draw();
	PlanetManager::GetInstance().Draw();
	pVehicle->GetMesh()->Draw();
}

// ==================================================================================================================================================== //
// ====================================================================== CLEANUP ===================================================================== //
// ==================================================================================================================================================== //

void SpaceManager::Cleanup() {
	PlanetManager::GetInstance().Cleanup();
	
	if (pObjectSkybox) {
		delete pObjectSkybox;
		pObjectSkybox = nullptr;
	}
}