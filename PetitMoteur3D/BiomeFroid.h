#pragma once

#include "Biome.h"

class BiomeFroid : public Biome
{
	virtual void Init() override;
	virtual void ReplaceAnimals() override {};
	virtual void AddMysteriesBox() override {};

	void InitTriggers();
	void InitTriggChangementBiome();

	void InitReliefs();
	void InitMountains();
	void InitRocks();

	void InitDeathZones();
	void InitWaterZones();

	void InitBuildings();
	void InitHouses();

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

	std::vector<ChargeurOBJ> chargeursArbres;
};

