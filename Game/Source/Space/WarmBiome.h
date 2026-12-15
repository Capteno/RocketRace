#pragma once
#include "Space/Biome.h"

#include <PxPhysicsAPI.h>

#include <utility>

namespace RocketRace
{
	class WarmBiome : public Biome
	{
	private:
		// Reliefs
		void InitReliefs();
		void InitMountains();
		void InitMountainsArches();
		void InitBridges();
		void InitJumps();
		void InitExitWall();

		// Zones mortelles (lave et eau)
		void InitDeathZones();
		void InitLava();
		void InitWaterZones();

		// Bâtiments
		void InitBuildings();
		void InitHouses();
		void InitStores();

		// Props
		void InitProps();
		void InitTrees();
		void InitBarriers();
		void InitHaybales();
		void InitFlags();
		void InitCones();

		// Animaux
		void InitAnimals();
		void InitCows();
		void CreateCow(physx::PxQuat quat);
		void ReplaceCows();

		// Triggers
		void InitTriggers();
		void InitTriggChangeBiome();
		void InitTriggGoalCow();
		void InitTriggTunnel();

		// Création des bâtiments et des arbres
		void CreateHouse(physx::PxQuat quat);
		void CreateHouse1(physx::PxQuat quat);
		void CreateHouse2(physx::PxQuat quat);
		void CreateStore(physx::PxQuat quat);
		void CreateTree(physx::PxQuat quat, std::pair<int, int> pair);

	public:
		// ===== Cycle de vie =====
		virtual void Init() override;
		void InitBoostsAndMysteryBoxes();

		// ===== Remise en place =====
		virtual void ReplaceBonusMalus() override;
		virtual void ReplaceAnimals() override;
	};
} // namespace RocketRace
