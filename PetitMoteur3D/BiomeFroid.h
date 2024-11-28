#pragma once

#include "Biome.h"

class BiomeFroid : public Biome
{
	virtual void Init() override;

	void InitTriggBiomeColdToWarm();

	void InitMountainsBiomeCold();

	void InitTreesBiomeCold();

	void InitBoostsBiomeCold();

	void InitHousesBiomeCold();
};

