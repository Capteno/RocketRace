#pragma once

#include "Gameplay/BoostTier.h"
#include "Utils/Singleton.h"

#include <array>

namespace RocketRace
{
	class BonusMalusManager : public Singleton<BonusMalusManager>
	{
	private:
		int pixelationTime	= -1;
		int timeResize			= -1;
		int timeRainbowOutline		= -1;
		int timeNight			= -1;

		std::array<int, BOOST_TIER_COUNT> boostTimes = { -1, -1, -1 };	// un flou par niveau, ils peuvent se chevaucher

		bool isFullScreen		= false;
		int previousPosX		= 0;
		int previousPosY		= 0;
		int previousWidth		= 0;
		int previousHeight		= 0;

	public:
		int GetResizeTime() const noexcept			{ return timeResize; }
		int GetPixelationTime() const noexcept		{ return pixelationTime; }
		int GetRainbowOutlineTime() const noexcept		{ return timeRainbowOutline; }
		int GetNightTime() const noexcept			{ return timeNight; }
		bool IsNight() const noexcept			{ return timeNight >= 0; }

		void Init() noexcept;
		void Reset() noexcept;

		void Resize();
		void Pixelation() noexcept;
		void RainbowOutline() noexcept;
		void Night() noexcept;
		void Boost(BoostTier tier) noexcept;

		void Update();
	};
} // namespace RocketRace
