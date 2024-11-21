#pragma once

class SpaceManager
{
private:
    SpaceManager() = default;
    ~SpaceManager() = default;

    SpaceManager(const SpaceManager&) = delete;
    SpaceManager& operator=(const SpaceManager&) = delete;

    DirectXMeshObject* pObjectSkybox = nullptr;
    DynamicMeshObject* pStorm = nullptr;

    unsigned int level = 1;
    bool isStormHemisphereTop = true;

public:
    static SpaceManager& GetInstance() {
        static SpaceManager instance;
        return instance;
    }

    DynamicMeshObject* GetStorm() { return pStorm; }
    bool GetIsStormHemisphereTop() { return isStormHemisphereTop; }

    void RestartLevel() { level = 1; }

    void Init();

	void InitSkybox();

    void InitStorm();

	void SimulateGravity();

    void Update();

    void UpdateActorsPhysX();

    void MoveStorm();

	void Anime(float tempsEcoule);

	void Draw();

	void DrawShadowMap();



	void Cleanup();
};