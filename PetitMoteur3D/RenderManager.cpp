#include "stdafx.h"
#include "RenderManager.h"

void RenderManager::AddMeshAlwaysRendered(DirectXMeshObject* _meshObject) {
    if (_meshObject != nullptr)
        meshAlwaysRendered.push_back(_meshObject);
}

void RenderManager::AddMeshCurrentBiome(DirectXMeshObject* _meshObject) {
    if (_meshObject != nullptr)
        meshCurrentBiome.push_back(_meshObject);
}

void RenderManager::RenderScene() {
    meshAlwaysRendered.insert(meshAlwaysRendered.end(), meshCurrentBiome.begin(), meshCurrentBiome.end()); // On ajoute les meshs du biome actuelles à rendre
    for (auto& meshObject : meshAlwaysRendered) {
        meshObject->GetMesh()->Draw();
    }
}

void RenderManager::AnimeScene(float tempsEcoule) {
    meshAlwaysRendered.insert(meshAlwaysRendered.end(), meshCurrentBiome.begin(), meshCurrentBiome.end()); // On ajoute les meshs du biome actuelles à rendre
    for (auto& meshObject : meshAlwaysRendered) {
        meshObject->GetMesh()->Anime(tempsEcoule);
    }
}
