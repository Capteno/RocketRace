#pragma once

#include "Biome.h"

class BiomeFroid : public Biome
{
public:
	virtual void Init() override;
	virtual void ReplaceAnimals() override {};
	virtual void ReplaceBonusMalus() override {};

	void InitTriggers();
	void InitTriggChangementBiome();

	void InitReliefs();
	void InitExitWall();
	void InitMountains();
	void InitRocks();

	void InitDeathZones();
	void InitWaterZones();

	void InitBuildings();
	void InitHouses();
	void InitCastle();

	void InitProps();
	void InitTrees();

	void InitAnimals();
	void InitPenguins();

	void InitBonusMalus();
	void InitMalus();
	void InitBonus();
	void InitMysteries();
	void InitBoosts();	


	void CreateHouse(PxQuat quat);
	void CreateHouse1(PxQuat quat);
	void CreateHouse2(PxQuat quat);
};

