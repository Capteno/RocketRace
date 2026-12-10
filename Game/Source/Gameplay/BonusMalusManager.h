#pragma once

#include "Utils/Singleton.h"

namespace RocketRace
{
	class BonusMalusManager : public Singleton<BonusMalusManager>
	{
	private:
		int pixelationTime	= -1;
		int timeResize			= -1;
		int timeRainbowOutline		= -1;
		int timeNight			= -1;

		int timeBoost			= -1;
		int timeSuperBoost		= -1;
		int timeSuperSuperBoost = -1;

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

		void Init() noexcept;
		void Reset() noexcept;

		void Resize();
		void Pixelation() noexcept;
		void RainbowOutline() noexcept;
		void Night() noexcept;
		void Boost() noexcept;
		void SuperBoost() noexcept;
		void SuperSuperBoost() noexcept;

		void Update();
	};
} // namespace RocketRace
