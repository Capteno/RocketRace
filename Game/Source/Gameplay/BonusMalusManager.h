#pragma once

#include "Gameplay/BoostTier.h"
#include "Utils/Singleton.h"

#include <array>

namespace RocketRace
{
	class BonusMalusManager : public Singleton<BonusMalusManager>
	{
	private:
		// Durées restantes des effets, en frames (-1 : inactif)
		int pixelationTime = -1;
		int timeResize = -1;
		int timeRainbowOutline = -1;
		int timeNight = -1;

		std::array<int, BOOST_TIER_COUNT> boostTimes = { -1, -1, -1 };	// un flou par niveau, ils peuvent se chevaucher

		// État de la fenêtre avant le malus « resize », restauré à la fin
		bool isFullScreen = false;
		int previousPosX = 0;
		int previousPosY = 0;
		int previousWidth = 0;
		int previousHeight = 0;

	public:
		// ===== Cycle de vie =====
		void Init() noexcept;
		void Reset() noexcept;
		void Update();

		// ===== Déclenchement des effets =====
		void Resize();
		void Pixelation() noexcept;
		void RainbowOutline() noexcept;
		void Night() noexcept;
		void Boost(BoostTier tier) noexcept;

		// ===== Accesseurs =====
		int GetResizeTime() const noexcept { return timeResize; }
		int GetPixelationTime() const noexcept { return pixelationTime; }
		int GetRainbowOutlineTime() const noexcept { return timeRainbowOutline; }
		int GetNightTime() const noexcept { return timeNight; }
		bool IsNight() const noexcept { return timeNight >= 0; }
	};
} // namespace RocketRace
