#pragma once

#include "GameObject/DynamicMeshObject.h"
#include "Space/Biome.h"

#include <PxPhysicsAPI.h>

#include <string>
#include <vector>

namespace RocketRace
{
	class ColdBiome : public Biome
	{
	public:
		std::vector< DynamicMeshObject*> GetPenguins();
		std::vector< DynamicMeshObject*> GetPolarBears();/*
		const std::vector<PxVec3> dimensionPhysXArbres = { PxVec3(1.1f, 4.0f, 1.1f), PxVec3(1.1f, 4.0f, 1.1f), PxVec3(1.1f, 4.0f, 1.1f), PxVec3(0.75f, 4.0f, 0.75f), PxVec3(0.75f, 4.0f, 0.75f), PxVec3(0.75f, 4.0f, 0.75f) };*/

		virtual void Init() override;

		void InitTriggers();
		void InitTriggChangeBiome();
		void InitTriggTunnel();

		void InitReliefs();

		void InitMountains();
		void InitRocks();
		void InitJump();
		void InitExitWall();

		void InitMoon();

		void InitDeathZones();

		void InitIcyTerrain();

		void InitBuildings();
		void InitHouses();
		void InitIgloos();
		void InitCastle();
		void InitWalls();
		void InitWall1();
		void InitWall2();
		void InitWall3();
		void InitWall4();
		void InitWall5();
		void InitTower1();
		void InitTower2();
		void InitTower3();

		void InitProps();
		void InitForest();
		void InitTrees();
		void InitChristmasTrees();
		void InitGifts();
		void InitSnowman();
		void InitBarriers(std::string filePath, std::string fileName, int endTurn);
		void InitSmallCones(std::string filePath, std::string fileName, int endTurn);
		void InitBigCones(std::string filePath, std::string fileName, int endTurn);
		void InitFlags();

		void InitBoostsMysteries();

		void InitAnimals();
		void InitPenguins();
		void InitBears();

		void CreateBear(physx::PxQuat quat);

		void CreatePenguin(physx::PxQuat quat);

		void CreateHouse(physx::PxQuat quat);
		void CreateHouse1(physx::PxQuat quat);
		void CreateHouse2(physx::PxQuat quat);

		virtual void ReplaceBonusMalus() override;
		virtual void ReplaceAnimals() override;
		void ReplacePenguins();
		void ReplacePolarBears();
	};
} // namespace RocketRace
