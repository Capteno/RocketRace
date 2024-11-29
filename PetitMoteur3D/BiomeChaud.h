#pragma once

#include "Biome.h"

class BiomeChaud : public Biome
{
public:
	std::vector< DynamicMeshObject*> GetCows();
private:
	virtual void Init() override;

	void InitTriggers();
	void InitTriggChangementBiome();

	void InitReliefs();
	void InitMountains();
	void InitMountainsArches();
	void InitBridges();
	void InitJumps();

	void InitDeathZones();
	void InitLava();
	void InitWaterZones();

	void InitBuildings();
	void InitHouses();
	void InitStores();

	void InitProps();
	void InitMountainsFlags();
	void InitTrees();
	void InitHaybales();
	void InitBarriers();


	void InitBoostsMysteries();
	void EraseAllBoostsMysteries();
	void InitMysteries();
	void InitBoosts();

	void InitAnimals();
	void InitCows();



	void CreateCow(PxQuat quat);

	void CreateHouse(PxQuat quat);
	void CreateHouse1(PxQuat quat);
	void CreateHouse2(PxQuat quat);

	void CreateStore(PxQuat quat);

	void CreateTree(PxQuat quat);


	virtual void AddMysteriesBox() override;
	virtual void ReplaceAnimals() override;
	void ReplaceCows();
};

