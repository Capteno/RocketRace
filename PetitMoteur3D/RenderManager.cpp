#include "stdafx.h"
#include "RenderManager.h"
#include "CameraManager.h"
#include <fstream>

void RenderManager::AddMeshAlwaysRendered(DirectXMeshObject* _meshObject) {
    if (_meshObject != nullptr)
        meshAlwaysRendered.push_back(_meshObject);
}

void RenderManager::AddMeshCurrentBiome(DirectXMeshObject* _meshObject) {
    if (_meshObject != nullptr)
        meshCurrentBiome.push_back(_meshObject);
}

void RenderManager::RenderScene() {

    std::vector<DirectXMeshObject*> allMeshToRender;
    allMeshToRender.insert(allMeshToRender.end(), meshAlwaysRendered.begin(), meshAlwaysRendered.end());
    allMeshToRender.insert(allMeshToRender.end(), meshCurrentBiome.begin(), meshCurrentBiome.end());

    CameraManager::GetInstance().ExtractFrustumPlanes(CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj()); // update frustrum plane
    for (auto& meshObject : allMeshToRender) {
        meshObject->GetMesh()->Draw();
    }
}

void RenderManager::AnimeScene(float tempsEcoule) {

    std::vector<DirectXMeshObject*> allMeshToRender;
    allMeshToRender.insert(allMeshToRender.end(), meshAlwaysRendered.begin(), meshAlwaysRendered.end());
    allMeshToRender.insert(allMeshToRender.end(), meshCurrentBiome.begin(), meshCurrentBiome.end());

    for (auto& meshObject : allMeshToRender) {
        meshObject->GetMesh()->Anime(tempsEcoule);
    }
}
