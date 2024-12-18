#pragma once

struct STypeObject
{
	enum Enum
	{
		ePlanet = 0,

		eVehicule = 1,
		eCamera = 2,

		eHardObject = 3,
		eRelief = 4,
		eHayBale = 5,
		eDeadZone = 6,
		eExitWall = 7,

		eTriggerStorm = 8,
		eTriggerChangingBiome = 9,
		eTriggerEntryTunnel = 10,
		eTriggerExitTunnel = 11,
		eTriggerBoost = 12,
		eTriggerSuperBoost = 13,
		eTriggerMysterieBox = 14,
		eTriggerGoalVache = 15,

		eVache = 16,
		ePenguin = 17,
		ePolarBear =18,

		eIceIn = 19,
		eIceOut = 20,
	};
};