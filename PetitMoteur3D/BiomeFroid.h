#pragma once

#include "Biome.h"

class BiomeFroid : public Biome
{
public:
	std::vector< DynamicMeshObject*> GetPenguins();

	virtual void Init() override;

	void InitTriggers();
	void InitTriggChangementBiome();
	void InitTriggTunnel();

	void InitReliefs();
	
	void InitMountains();
	void InitRocks();
	void InitExitWall();

	void InitMoon();

	void InitDeathZones();
	void InitWaterZones();

	void InitIcyTerrain();

	void InitBuildings();
	void InitHouses();
	void InitCastle();

	void InitProps();
	void InitTrees();
	void InitBarrieres(std::string filePath, std::string fileName, int endTurn);
	void InitPetitsCones(std::string filePath, std::string fileName, int endTurn);
	void InitGrandsCones(std::string filePath, std::string fileName, int endTurn);

	void InitBoostsMysteries();
	void EraseAllBoosts();
	void EraseAllMysteries();
	void EraseAllBoostsMysteries();

	void InitAnimals();
	void InitPenguins();

	void CreatePenguin(PxQuat quat);
	void CreatePenguin1(PxQuat quat);
	void CreatePenguin2(PxQuat quat);

	void CreateHouse(PxQuat quat);
	void CreateHouse1(PxQuat quat);
	void CreateHouse2(PxQuat quat);

	virtual void ReplaceBonusMalus() override;
	virtual void ReplaceAnimals() override;
	void ReplacePenguins();
};

