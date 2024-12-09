#pragma once

struct STypeObject
{
	enum Enum
	{
		eGravityCenter = 0,
		ePlanet = 1,

		eVehicule = 2,
		eCamera = 3,

		eHardObject = 4,
		eDeadZone = 5,
		eExitWall = 6,

		eTriggerStorm = 7,
		eTriggerChangingBiome = 8,
		eTriggerEntryTunnel = 9,
		eTriggerExitTunnel = 10,
		eTriggerBoost = 11,
		eTriggerMysterieBox = 12,
		eTriggerGoalVache = 13,

		eVache = 14,
		ePenguin = 15,
	};
};