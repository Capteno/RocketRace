#include "stdafx.h"
#include "RenderManager.h"

void RenderManager::AddMeshObject(DirectXMeshObject* _meshObject) {
    if (_meshObject != nullptr)
        meshObjects.push_back(_meshObject);
}

void RenderManager::RenderScene() {
    for (auto& meshObject : meshObjects) {
        meshObject->GetMesh()->Draw();
    }
}

void RenderManager::AnimeScene(float tempsEcoule) {
    for (auto& meshObject : meshObjects) {
        meshObject->GetMesh()->Anime(tempsEcoule);
    }
}
