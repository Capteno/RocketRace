#pragma once

namespace PM3D
{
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
			eTriggerSuperSuperBoost = 13,
			eTriggerMysterieBox = 14,
			eTriggerGoalVache = 15,

			// === Animaux === //

			eVache = 16,
			ePenguin = 17,
			ePolarBear =18,

			// === Glace === //

			eIceIn = 19,
			eIceOut = 20,
		};
	};
} // namespace PM3D
