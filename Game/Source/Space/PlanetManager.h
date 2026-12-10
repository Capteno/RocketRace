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
	enum class BiomeType {
		Warm,
		Cold
	};

	class PlanetManager : public Singleton<PlanetManager>
	{
	private:
		std::vector<std::unique_ptr<GameObject>> mountains;
		std::unique_ptr<GameObject> sphere;

		WarmBiome biomeWarm;                           // Biome A
		ColdBiome biomeCold;                           // Biome B
		Biome* currentBiome = &biomeWarm;              // On commence dans le Biome A
		Biome* otherBiome = &biomeCold;

		std::unique_ptr<GameObject> equator;

		bool isChangingBiome = false;

	public:
		// Getters
		const std::vector<std::unique_ptr<GameObject>>& GetMountains() const noexcept { return mountains; }
		GameObject*               GetSphere() noexcept         { return sphere.get(); }
		WarmBiome*                     GetBiomeWarm() noexcept      { return &biomeWarm; }
		ColdBiome*                     GetBiomeCold() noexcept      { return &biomeCold; }
		Biome*                          GetCurrentBiome() noexcept   { return currentBiome; }
		GameObject*               GetEquator() noexcept       { return equator.get(); }

		void SetChangingBiome(bool value) noexcept { isChangingBiome = value; }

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
