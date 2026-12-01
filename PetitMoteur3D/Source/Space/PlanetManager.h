#pragma once

#include "Core/MoteurWindows.h"
#include "Space/BiomeChaud.h"
#include "Space/BiomeFroid.h"

#include <vector>

enum BiomeType {
	eBiomeWarm,
	eBiomeCold
};

class PlanetManager
{
private:
    PlanetManager() = default;
    ~PlanetManager() {
        for (auto& moutain : pMountains) {
            delete moutain;
            moutain = nullptr;
        }
        pMountains.clear();
    }

    PlanetManager(const PlanetManager&) = delete;
    PlanetManager& operator=(const PlanetManager&) = delete;

    std::vector<StaticMeshObject*> pMountains;
    StaticMeshObject* pSphere = nullptr;

    BiomeChaud* pBiomeWarm = new BiomeChaud();      // Biome A
    BiomeFroid* pBiomeCold = new BiomeFroid();      // Biome B
    Biome* pCurrentBiome = pBiomeWarm;              // On commence dans le Biome A
    Biome* pOtherBiome = pBiomeCold;    

    StaticMeshObject* pEquateur = nullptr;

    bool isChangingBiome = false;

public:
    static PlanetManager& GetInstance() {
        static PlanetManager instance;
        return instance;
    }

	// Getters
    std::vector<StaticMeshObject*>  GetMountains()&    { return pMountains; }
    StaticMeshObject*               GetSphere() noexcept         { return pSphere; }
    BiomeChaud*                     GetBiomeWarm() noexcept      { return pBiomeWarm; }
    BiomeFroid*                     GetBiomeCold() noexcept      { return pBiomeCold; }
    Biome*                          GetCurrentBiome() noexcept   { return pCurrentBiome; }
    StaticMeshObject*               GetEquateur() noexcept   { return pEquateur; }

    void SetIsChangingBiome(bool _bool) noexcept { isChangingBiome = _bool; }

    void InitAllObjects();
    void InitSphere();

    void InitMountains();

    void InitTriggerEquateur();

	void SimulateGravity();

    void Update();
    void UpdateCurrentBiome() noexcept;
    void UpdatePhysXActors();
    void UpdateSoundsNewBiome();

    void Anime(float tempsEcoule) noexcept;

	void Draw();
	void DrawShadowMap(STypeLight::Enum typeLight);

    void Cleanup() noexcept;
};