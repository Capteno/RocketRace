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
		eTriggerMysterieBox = 13,
		eTriggerGoalVache = 14,

		eVache = 15,
		ePenguin = 16,
		ePolarBear =17,

		eIceIn = 18,
		eIceOut = 19,
	};
};