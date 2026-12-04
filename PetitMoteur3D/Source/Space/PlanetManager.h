#pragma once

#include "GameObject/StaticMeshObject.h"
#include "Light/TypeLight.h"
#include "Space/Biome.h"
#include "Space/BiomeChaud.h"
#include "Space/BiomeFroid.h"

#include <memory>
#include <vector>

namespace PM3D
{
    enum BiomeType {
    	eBiomeWarm,
    	eBiomeCold
    };

    class PlanetManager
    {
    private:
        PlanetManager() = default;
        ~PlanetManager() = default;

        PlanetManager(const PlanetManager&) = delete;
        PlanetManager& operator=(const PlanetManager&) = delete;

        std::vector<std::unique_ptr<StaticMeshObject>> pMountains;
        std::unique_ptr<StaticMeshObject> pSphere;

        BiomeChaud biomeWarm;                           // Biome A
        BiomeFroid biomeCold;                           // Biome B
        Biome* pCurrentBiome = &biomeWarm;              // On commence dans le Biome A
        Biome* pOtherBiome = &biomeCold;

        std::unique_ptr<StaticMeshObject> pEquateur;

        bool isChangingBiome = false;

    public:
        static PlanetManager& GetInstance() {
            static PlanetManager instance;
            return instance;
        }

    	// Getters
        const std::vector<std::unique_ptr<StaticMeshObject>>& GetMountains() const noexcept { return pMountains; }
        StaticMeshObject*               GetSphere() noexcept         { return pSphere.get(); }
        BiomeChaud*                     GetBiomeWarm() noexcept      { return &biomeWarm; }
        BiomeFroid*                     GetBiomeCold() noexcept      { return &biomeCold; }
        Biome*                          GetCurrentBiome() noexcept   { return pCurrentBiome; }
        StaticMeshObject*               GetEquateur() noexcept       { return pEquateur.get(); }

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

    	void Draw();
    	void DrawShadowMap(STypeLight::Enum typeLight);

        void Cleanup() noexcept;
    };
} // namespace PM3D
