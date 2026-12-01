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
    StaticMeshObject* pStorm = nullptr;

    unsigned int level = 0;
    bool isStormHemisphereTop = true;

public:
    static SpaceManager& GetInstance() noexcept {
        static SpaceManager instance;
        return instance;
    }

    float GetPercent(); // Distance en pourcentage entre le véhicule et la tempete

    StaticMeshObject* GetStorm() noexcept { return pStorm; }
    bool GetIsStormHemisphereTop() const noexcept { return isStormHemisphereTop; }

    int  GetCurrentLevel() const noexcept { return level; }
    void RestartLevel() noexcept { level = 1; VehicleManager::GetInstance().GetVehicle()->RestartLevel(); }
    void RestartGame();

    void Init();

	void InitSkybox();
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