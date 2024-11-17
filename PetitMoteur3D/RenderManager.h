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
    std::vector<DirectXMeshObject*> meshAlwaysRendered;
    std::vector<DirectXMeshObject*> meshCurrentBiome;

public:
    static RenderManager& GetInstance() {
        static RenderManager instance;
        return instance;
    }

    void RenderScene();
    void AnimeScene(float tempsEcoule);

    std::vector<DirectXMeshObject*>& GetMeshAlwaysRendered()    { return meshAlwaysRendered; }
    void AddMeshAlwaysRendered(DirectXMeshObject* _meshObject);

    std::vector<DirectXMeshObject*>& GetMeshCurrentBiome()      { return meshCurrentBiome; }
    void AddMeshCurrentBiome(DirectXMeshObject* _meshObject);

	void Cleanup() {
        for (auto& mesh : meshAlwaysRendered) {
			delete mesh;
			mesh = nullptr;
        }

		for (auto& mesh : meshCurrentBiome) {
			delete mesh;
			mesh = nullptr;
		}

		meshAlwaysRendered.clear();
		meshCurrentBiome.clear();
	}
};
