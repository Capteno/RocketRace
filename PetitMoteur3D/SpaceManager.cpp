#include "stdafx.h"
#include "SpaceManager.h"
#include "PlanetManager.h"


void SpaceManager::Init() {
	InitSkybox();
	PlanetManager::GetInstance().InitAllObjects();
}

void SpaceManager::InitSkybox() {

	// Création du mesh
	auto pSkybox = std::make_unique<Skybox>(20.0f, 20.0f, 20.0f, MoteurWindows::GetInstance().GetDispositif());
	pSkybox->SetTexture(TextureManager::GetInstance().GetNewTexture2(L"Textures/skymap2.dds", MoteurWindows::GetInstance().GetDispositif())); // RENOMMER GETNEWTEXTURE2

	// Création de l'objet DirectXMeshObject
	DirectXMeshObject* pObjectSkybox = new DirectXMeshObject(std::move(pSkybox), SWhenRendSimul::eAlwaysRendSimul);
}