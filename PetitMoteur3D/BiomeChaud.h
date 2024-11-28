#pragma once

#include "Biome.h"

class BiomeChaud : public Biome
{
	virtual void Init() override;

	void InitTriggBiomeWarmToCold();

	void InitMountainsBiomeWarm();

	void InitLavaBiomeWarm();

	void InitWaterZonesBiomeWarm();

	void InitTreesBiomeWarm();

	void InitHaybalesBiomeWarm();

	void InitInclinesBiomeWarm();

	void InitBarriersBiomeWarm();

	void InitBoostsBiomeWarm();

	void InitHousesBiomeWarm();

	void InitCowsBiomeWarm();
};

