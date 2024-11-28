#pragma once

#include "Biome.h"

class BiomeFroid : public Biome
{
	virtual void Init() override;
	virtual void ReplaceAnimals() override {};

	void InitTriggBiomeColdToWarm();

	void InitMountainsBiomeCold();

	void InitTreesBiomeCold();

	void InitBoostsBiomeCold();

	void InitHousesBiomeCold();
};

