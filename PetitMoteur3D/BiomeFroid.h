#pragma once

#include "Biome.h"

class BiomeFroid : public Biome
{
public:
	std::vector< DynamicMeshObject*> GetPenguins();
	std::vector< DynamicMeshObject*> GetPolarBears();

	virtual void Init() override;

	void InitTriggers();
	void InitTriggChangementBiome();
	void InitTriggTunnel();

	void InitReliefs();
	
	void InitMountains();
	void InitRocks();
	void InitJump();
	void InitExitWall();

	void InitMoon();

	void InitDeathZones();
	void InitWaterZones();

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
	void InitArbresNoel();
	void InitGifts();
	void InitSnowman();
	void InitBarrieres(std::string filePath, std::string fileName, int endTurn);
	void InitPetitsCones(std::string filePath, std::string fileName, int endTurn);
	void InitGrandsCones(std::string filePath, std::string fileName, int endTurn);
	void InitFlags();

	void InitBoostsMysteries();

	void InitAnimals();
	void InitPenguins();
	void InitBears();

	void CreateBear(PxQuat quat);

	void CreatePenguin(PxQuat quat);
	void CreatePenguin1(PxQuat quat);
	void CreatePenguin2(PxQuat quat);

	void CreateHouse(PxQuat quat);
	void CreateHouse1(PxQuat quat);
	void CreateHouse2(PxQuat quat);

	void CreateIgloo(PxQuat quat);

	virtual void ReplaceBonusMalus() override;
	virtual void ReplaceAnimals() override;
	void ReplacePenguins();
	void ReplacePolarBears();
};

