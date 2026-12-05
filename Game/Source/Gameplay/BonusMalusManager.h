#pragma once

#include "Utils/Singleton.h"

namespace RocketRace
{
	class BonusMalusManager : public Singleton<BonusMalusManager>
	{
	private:
		int timePixelisation	= -1;
		int timeResize			= -1;
		int timeColorEffect		= -1;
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
		int GetPixelisationTime() const noexcept		{ return timePixelisation; }
		int GetColorEffectTime() const noexcept		{ return timeColorEffect; }
		int GetNightTime() const noexcept			{ return timeNight; }

		void Init() noexcept;
		void Reset() noexcept;

		void Resize();
		void Pixelisation() noexcept;
		void ColorEffect() noexcept;
		void Night() noexcept;
		void Boost() noexcept;
		void SuperBoost() noexcept;
		void SuperSuperBoost() noexcept;

		void Update();
	};
} // namespace RocketRace
