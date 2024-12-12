#pragma once

#include "GameObject/StaticMeshObject.h"

class SpaceManager
{
private:
    SpaceManager() = default;
    ~SpaceManager() = default;

    SpaceManager(const SpaceManager&) = delete;
    SpaceManager& operator=(const SpaceManager&) = delete;

    DirectXMeshObject* pObjectSkybox = nullptr;
	DirectXMeshObject* pObjectBox = nullptr;
    StaticMeshObject* pStorm = nullptr;

    unsigned int level = 1;
    bool isStormHemisphereTop = true;

public:
    static SpaceManager& GetInstance() {
        static SpaceManager instance;
        return instance;
    }

    float GetPercent(); // Distance en pourcentage entre le véhicule et la tempete

    StaticMeshObject* GetStorm() { return pStorm; }
    bool GetIsStormHemisphereTop() { return isStormHemisphereTop; }

    int GetCurrentLevel() { return level; }
    void RestartLevel() { level = 1; }
    void RestartGame();

    void Init();

	void InitSkybox();
    void InitBox();
    void InitStorm();

	void SimulateGravity();

    void Update();

    void MoveStorm();

	void Anime(float tempsEcoule);

	void Draw();
	void DrawTransparent();

	void DrawShadowMap(STypeLight::Enum typeLight);



	void Cleanup();
};