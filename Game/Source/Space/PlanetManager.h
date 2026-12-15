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
	class PlanetManager : public Singleton<PlanetManager>
	{
	private:
		// Objets communs aux deux biomes
		std::vector<std::unique_ptr<GameObject>> mountains;
		std::unique_ptr<GameObject> sphere;

		// Biomes : on commence dans le biome chaud
		WarmBiome biomeWarm;
		ColdBiome biomeCold;
		Biome* currentBiome = &biomeWarm;
		Biome* otherBiome = &biomeCold;

		std::unique_ptr<GameObject> equator;

		bool isChangingBiome = false;

		// Création
		void InitSphere();
		void InitMountains();
		void InitTriggerEquator();

		// Changement de biome
		void UpdateCurrentBiome() noexcept;
		void UpdatePhysXActors();
		void UpdateSoundsNewBiome();

	public:
		// ===== Cycle de vie =====
		void InitAllObjects();
		void SimulateGravity();
		void Update();

		// ===== Rendu =====
		void Draw();
		void DrawShadowMap(LightId lightId);

		// ===== Accesseurs =====
		const std::vector<std::unique_ptr<GameObject>>& GetMountains() const noexcept { return mountains; }
		GameObject* GetSphere() noexcept { return sphere.get(); }
		WarmBiome* GetBiomeWarm() noexcept { return &biomeWarm; }
		ColdBiome* GetBiomeCold() noexcept { return &biomeCold; }
		Biome* GetCurrentBiome() noexcept { return currentBiome; }
		GameObject* GetEquator() noexcept { return equator.get(); }
		void SetChangingBiome(bool value) noexcept { isChangingBiome = value; }
	};
} // namespace RocketRace
