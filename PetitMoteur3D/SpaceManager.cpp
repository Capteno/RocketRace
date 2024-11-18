#include "stdafx.h"

#include "PlanetManager.h"
#include "MoteurWindows.h"
#include "SpaceManager.h"


void SpaceManager::Init() {
	InitSkybox();
	PlanetManager::GetInstance().InitAllObjects();
}

void SpaceManager::InitSkybox() {

	// Création du mesh
	auto pSkybox = std::make_unique<Skybox>(20.0f, 20.0f, 20.0f, MoteurWindows::GetInstance().GetDispositif());
	pSkybox->SetTexture(TextureManager::GetInstance().GetNewTextureCubeMap(L"Textures/skymap2.dds", MoteurWindows::GetInstance().GetDispositif())); // RENOMMER GetNewTextureCubeMap

	// Création de l'objet DirectXMeshObject
	pObjectSkybox = new DirectXMeshObject(std::move(pSkybox), SWhenRendSimul::eAlwaysRendSimul);
}

void SpaceManager::Cleanup() {
	PlanetManager::GetInstance().Cleanup();
	
	if (pObjectSkybox) {
		delete pObjectSkybox;
		pObjectSkybox = nullptr;
	}
}