#pragma once

namespace PM3D
{
	struct SSelectedView
	{
		enum Enum {
			CURRENT_VIEW = 0,
			FREE_VIEW = 1,
			LEVEL_VIEW = 2,
			FIRST_VIEW = 3,
			THIRD_VIEW = 4,
			BACK_VIEW = 5,
			SUN_VIEW = 6,
			MOON_VIEW = 7,
			SPOT1_VIEW = 8,
			SPOT2_VIEW = 9,
			SPOT3_VIEW = 10,
			HLG_VIEW = 11,
			HLD_VIEW = 12,
			PROJG_VIEW = 13,
			PROJD_VIEW = 14,
			MINIMAP_VIEW = 15,
		};
	};
} // namespace PM3D
