#pragma once

#include "GameObject/DynamicMeshObject.h"
#include "Space/Biome.h"

#include <PxPhysicsAPI.h>

#include <vector>

namespace RocketRace
{
	class WarmBiome : public Biome
	{
	public:
		std::vector< DynamicMeshObject*> GetCows();

		virtual void Init() override;

		void InitTriggers();
		void InitTriggChangeBiome();
		void InitTriggGoalCow();
		void InitTriggTunnel();

		void InitReliefs();
		void InitMountains();
		void InitMountainsArches();
		void InitBridges();
		void InitJumps();
		void InitExitWall();

		void InitDeathZones();
		void InitLava();
		void InitWaterZones();

		void InitBuildings();
		void InitHouses();
		void InitStores();

		void InitProps();
		void InitFlags();
		void InitTrees();
		void InitHaybales();
		void InitBarriers();
		void InitPlots();

		void InitBoostsMysteries();

		void InitAnimals();
		void InitCows();

		void CreateCow(physx::PxQuat quat);

		void CreateHouse(physx::PxQuat quat);
		void CreateHouse1(physx::PxQuat quat);
		void CreateHouse2(physx::PxQuat quat);

		void CreateStore(physx::PxQuat quat);

		void CreateTree(physx::PxQuat quat, std::pair <int, int> pair);

		virtual void ReplaceBonusMalus() override;
		virtual void ReplaceAnimals() override;
		void ReplaceCows();
	};
} // namespace RocketRace
