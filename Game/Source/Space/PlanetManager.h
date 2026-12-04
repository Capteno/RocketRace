#pragma once

#include "GameObject/StaticMeshObject.h"
#include "Light/TypeLight.h"
#include "Space/Biome.h"
#include "Space/ColdBiome.h"
#include "Space/WarmBiome.h"

#include <memory>
#include <vector>

namespace RocketRace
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

		WarmBiome biomeWarm;                           // Biome A
		ColdBiome biomeCold;                           // Biome B
		Biome* pCurrentBiome = &biomeWarm;              // On commence dans le Biome A
		Biome* pOtherBiome = &biomeCold;

		std::unique_ptr<StaticMeshObject> pEquator;

		bool isChangingBiome = false;

	public:
		static PlanetManager& GetInstance() {
			static PlanetManager instance;
			return instance;
		}

		// Getters
		const std::vector<std::unique_ptr<StaticMeshObject>>& GetMountains() const noexcept { return pMountains; }
		StaticMeshObject*               GetSphere() noexcept         { return pSphere.get(); }
		WarmBiome*                     GetBiomeWarm() noexcept      { return &biomeWarm; }
		ColdBiome*                     GetBiomeCold() noexcept      { return &biomeCold; }
		Biome*                          GetCurrentBiome() noexcept   { return pCurrentBiome; }
		StaticMeshObject*               GetEquator() noexcept       { return pEquator.get(); }

		void SetIsChangingBiome(bool _bool) noexcept { isChangingBiome = _bool; }

		void InitAllObjects();
		void InitSphere();

		void InitMountains();

		void InitTriggerEquator();

		void SimulateGravity();

		void Update();
		void UpdateCurrentBiome() noexcept;
		void UpdatePhysXActors();
		void UpdateSoundsNewBiome();

		void Draw();
		void DrawShadowMap(STypeLight::Enum typeLight);

		void Cleanup() noexcept;
	};
} // namespace RocketRace
