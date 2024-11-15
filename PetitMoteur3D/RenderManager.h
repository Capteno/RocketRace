#pragma once

#include <vector>
#include "GameObject/DirectXMeshObject.h"

class RenderManager
{
private:
    RenderManager() = default;
    ~RenderManager() = default;

    RenderManager(const RenderManager&) = delete;
    RenderManager& operator=(const RenderManager&) = delete;

    // Stockage des objets mesh
    std::vector<DirectXMeshObject*> meshObjects;

public:
    static RenderManager& GetInstance() {
        static RenderManager instance;
        return instance;
    }

    void RenderScene();
    void AnimeScene(float tempsEcoule);

    std::vector<DirectXMeshObject*> GetMeshObjects() { return meshObjects; }
    void AddMeshObject(DirectXMeshObject* _meshObject);
};
