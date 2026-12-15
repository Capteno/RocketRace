#include "stdafx.h"
#include "Gameplay/BonusMalusManager.h"

#include "Core/WindowsEngine.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightManager.h"
#include "Render/PostFX/PostFXManager.h"
#include "UI/UIManager.h"
#include "Utils/Constants.h"
#include "Utils/Random.h"

#include <cmath>

using namespace DirectX;

namespace RocketRace
{
	namespace
	{
		// Malus « resize » : la fenêtre prend une taille et une position aléatoires, toujours entièrement dans l'écran
		void RandomResize()
		{
			const DeviceD3D11& device = *WindowsEngine::GetInstance().GetDevice();
			const int screenWidth = device.GetScreenWidth();
			const int screenHeight = device.GetScreenHeight();

			// Dimensions de la fenêtre, en fraction de l'écran
			const int width = Random::Int(static_cast<int>(MIN_WIDTH * screenWidth), static_cast<int>(MAX_WIDTH * screenWidth));
			const int height = Random::Int(static_cast<int>(MIN_HEIGHT * screenHeight), static_cast<int>(MAX_HEIGHT * screenHeight));

			const int posX = Random::Int(0, screenWidth - width);
			const int posY = Random::Int(0, screenHeight - height);

			WindowsEngine::GetInstance().SetResize(posX, posY, width, height);
		}
	}

	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void BonusMalusManager::Init() noexcept
	{
		pixelationTime = -1;
		timeResize = -1;
		timeRainbowOutline = -1;
		timeNight = -1;

		boostTimes.fill(-1);
	}

	void BonusMalusManager::Reset() noexcept
	{
		if (pixelationTime >= 0) {
			pixelationTime = 0;
		}
		if (timeResize >= 1) {
			timeResize = 1;
		}
		if (timeRainbowOutline >= 0) {
			timeRainbowOutline = 0;
		}
		if (timeNight >= 0) {
			timeNight = 0;
		}

		for (int& time : boostTimes) {
			if (time >= 0) {
				time = 0;
			}
		}
	}

	void BonusMalusManager::Update()
	{
		// ===== Pixelisation =====
		if (pixelationTime >= 0)
		{
			if (pixelationTime == 0) {
				PostFXManager::GetInstance().SetPixelationEnabled(false);
			}

			pixelationTime--;
		}

		// ===== Resize =====
		if (timeResize >= 0)
		{
			timeResize--;

			if (timeResize > 0 && WindowsEngine::GetInstance().IsFullScreen() == true) {
				WindowsEngine::GetInstance().GetDevice()->GetSwapChain()->SetFullscreenState(false, nullptr);
			}

			if (timeResize == 0) {
				if (isFullScreen) {
					WindowsEngine::GetInstance().GetDevice()->GetSwapChain()->SetFullscreenState(true, nullptr);
				}
				else {
					WindowsEngine::GetInstance().SetResize(previousPosX, previousPosY, previousWidth, previousHeight);
				}
				UIManager::GetInstance().ShowAllUI();
			}
			else if (timeResize % RESIZE_INTERVAL == 0)
			{
				RandomResize();
			}
		}

		// ===== Contour arc-en-ciel =====
		if (timeRainbowOutline >= 0)
		{
			float blurLevel = 1.0f * (cos(timeRainbowOutline / 100.0f * 2.0f * XM_PI) + 0.8f);
			blurLevel = blurLevel < 0.0f ? 0.0f : blurLevel;

			PostFXManager::GetInstance().GetRadialBlur().SetBlurLevel(blurLevel);

			if (timeRainbowOutline == 0)
			{
				PostFXManager::GetInstance().SetRainbowOutlineEnabled(false);
				PostFXManager::GetInstance().GetRadialBlur().SetBlurLevel(0);
			}
			timeRainbowOutline--;
		}

		// ===== Nuit =====
		if (timeNight >= 0)
		{
			if (timeNight == 0) {
				LightManager::GetInstance().Day();
				PostFXManager::GetInstance().SetBloomEnabled(false);
			}
			timeNight--;
		}

		// ===== Boosts ===== (le plus fort l'emporte s'ils se chevauchent)
		for (size_t tier = 0; tier < BOOST_TIER_COUNT; ++tier) {
			if (boostTimes[tier] >= 0) {
				const float intensity = static_cast<float>(tier + 1);	// 1, 2 ou 3
				PostFXManager::GetInstance().GetRadialBlur().SetBlurLevel(intensity * boostTimes[tier] / BOOST_BLUR_DURATION);
				boostTimes[tier]--;
			}
		}
	}

	// ==================================================================================================================================================== //
	// ============================================================= DÉCLENCHEMENT DES EFFETS ============================================================= //
	// ==================================================================================================================================================== //

	void BonusMalusManager::Resize()
	{
		// Premier déclenchement : on mémorise l'état de la fenêtre pour le restaurer à la fin
		if (timeResize == -1) {
			isFullScreen = WindowsEngine::GetInstance().IsFullScreen();

			RECT rc;
			GetWindowRect(WindowsEngine::GetInstance().GetHWND(), &rc);
			previousPosX = rc.left;
			previousPosY = rc.top;
			previousWidth = rc.right - rc.left;
			previousHeight = rc.bottom - rc.top;

			UIManager::GetInstance().HideAllUI();
		}
		timeResize = RESIZE_DURATION;
	}

	void BonusMalusManager::Pixelation() noexcept
	{
		pixelationTime = BONUS_MALUS_DURATION;
		PostFXManager::GetInstance().SetPixelationEnabled(true);
	}

	void BonusMalusManager::RainbowOutline() noexcept
	{
		timeRainbowOutline = BONUS_MALUS_DURATION;
		PostFXManager::GetInstance().SetRainbowOutlineEnabled(true);
	}

	void BonusMalusManager::Night() noexcept
	{
		timeNight = BONUS_MALUS_DURATION;
		LightManager::GetInstance().Night();
		PostFXManager::GetInstance().SetBloomEnabled(true);
	}

	void BonusMalusManager::Boost(BoostTier tier) noexcept
	{
		boostTimes[ToIndex(tier)] = BOOST_BLUR_DURATION;
		VehicleManager::GetInstance().GetVehicle()->TakeBoost(tier);
	}
} // namespace RocketRace
