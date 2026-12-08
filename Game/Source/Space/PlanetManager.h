#pragma once

#include "GameObject/GameObject.h"
#include "Light/LightId.h"
#include "Space/Biome.h"
#include "Space/ColdBiome.h"
#include "Space/WarmBiome.h"
#include "Utils/Singleton.h"

#include <memory>
#include <vector>

namespace RocketRace
{
	enum BiomeType {
		eBiomeWarm,
		eBiomeCold
	};

	class PlanetManager : public Singleton<PlanetManager>
	{
	private:
		std::vector<std::unique_ptr<GameObject>> pMountains;
		std::unique_ptr<GameObject> pSphere;

		WarmBiome biomeWarm;                           // Biome A
		ColdBiome biomeCold;                           // Biome B
		Biome* pCurrentBiome = &biomeWarm;              // On commence dans le Biome A
		Biome* pOtherBiome = &biomeCold;

		std::unique_ptr<GameObject> pEquator;

		bool isChangingBiome = false;

	public:
		// Getters
		const std::vector<std::unique_ptr<GameObject>>& GetMountains() const noexcept { return pMountains; }
		GameObject*               GetSphere() noexcept         { return pSphere.get(); }
		WarmBiome*                     GetBiomeWarm() noexcept      { return &biomeWarm; }
		ColdBiome*                     GetBiomeCold() noexcept      { return &biomeCold; }
		Biome*                          GetCurrentBiome() noexcept   { return pCurrentBiome; }
		GameObject*               GetEquator() noexcept       { return pEquator.get(); }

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
		void DrawShadowMap(LightId lightId);
	};
} // namespace RocketRace
