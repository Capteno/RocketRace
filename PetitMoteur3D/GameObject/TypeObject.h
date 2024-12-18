#pragma once

struct STypeObject
{
	enum Enum
	{
		ePlanet = 0,
		eVehicule = 1,

		// === Obstacles === //

		eHardObject = 2,
		eRelief = 3,
		eHayBale = 4,
		eDeadZone = 5,
		eExitWall = 6,

		// === Triggers === //

		eTriggerStorm = 7,
		eTriggerChangingBiome = 8,
		eTriggerEntryTunnel = 9,
		eTriggerExitTunnel = 10,
		eTriggerBoost = 11,
		eTriggerSuperBoost = 12,
		eTriggerMysterieBox = 13,
		eTriggerGoalVache = 14,

		// === Animaux === //

		eVache = 15,
		ePenguin = 16,
		ePolarBear =17,

		// === Glace === //

		eIceIn = 18,
		eIceOut = 19,
	};
};