#pragma once
#include "Space/Biome.h"

#include <PxPhysicsAPI.h>

#include <string>
#include <vector>

namespace RocketRace
{
	class ColdBiome : public Biome
	{
	private:
		// Animaux créés dans animals (Biome), gardés ici pour les remettre en place par espèce
		std::vector<GameObject*> penguins;
		std::vector<GameObject*> polarBears;

		// Reliefs
		void InitReliefs();
		void InitMountains();
		void InitRocks();
		void InitJump();
		void InitExitWall();

		// Décor et terrain
		void InitMoon();
		void InitDeathZones();
		void InitIcyTerrain();

		// Bâtiments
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

		// Props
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

		// Animaux
		void InitAnimals();
		void InitPenguins();
		void InitBears();
		void CreatePenguin(physx::PxQuat quat);
		void CreateBear(physx::PxQuat quat);
		void ReplacePenguins();
		void ReplacePolarBears();

		// Triggers
		void InitTriggers();
		void InitTriggChangeBiome();
		void InitTriggTunnel();

		// Maisons
		void CreateHouse(physx::PxQuat quat);
		void CreateHouse1(physx::PxQuat quat);
		void CreateHouse2(physx::PxQuat quat);

	public:
		// ===== Cycle de vie =====
		virtual void Init() override;
		void InitBoostsAndMysteryBoxes();

		// ===== Remise en place =====
		virtual void ReplaceBonusMalus() override;
		virtual void ReplaceAnimals() override;
	};
} // namespace RocketRace
