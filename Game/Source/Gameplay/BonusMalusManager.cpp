#include "stdafx.h"
#include "Gameplay/BonusMalusManager.h"

#include "Core/WindowsEngine.h"
#include "Effects/PostFX/PostFXManager.h"
#include "Utils/Constants.h"

#include <cmath>

using namespace DirectX;

namespace RocketRace
{
	void BonusMalusManager::Init() noexcept
	{
		pixelationTime	= -1;
		timeResize			= -1;
		timeRainbowOutline		= -1;
		timeNight			= -1;

		timeBoost = -1;
		timeSuperBoost = -1;
		timeSuperSuperBoost = -1;
	}
	void BonusMalusManager::Reset() noexcept
	{
		if (pixelationTime >= 0)	pixelationTime	= 0;
		if (timeResize >= 1)		timeResize			= 1;
		if (timeRainbowOutline >= 0)	timeRainbowOutline		= 0;
		if (timeNight >= 0)			timeNight			= 0;

		if (timeBoost >= 0)			timeBoost = 0;
		if (timeSuperBoost >= 0)	timeSuperBoost = 0;
		if (timeSuperSuperBoost >= 0)	timeSuperSuperBoost = 0;
	}

	void BonusMalusManager::Resize()
	{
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
		WindowsEngine::GetInstance().SetNight(true);
	}

	void BonusMalusManager::Boost() noexcept
	{
		timeBoost = BOOST_BLUR_DURATION;
		VehicleManager::GetInstance().GetVehicle()->SetTakingBoost(true);
	}

	void BonusMalusManager::SuperBoost() noexcept
	{
		timeSuperBoost = BOOST_BLUR_DURATION;
		VehicleManager::GetInstance().GetVehicle()->SetTakingSuperBoost(true);
	}

	void BonusMalusManager::SuperSuperBoost() noexcept
	{
		timeSuperSuperBoost = BOOST_BLUR_DURATION;
		VehicleManager::GetInstance().GetVehicle()->SetTakingSuperSuperBoost(true);
	}

	void BonusMalusManager::Update()
	{
		// ============ Pixelisation ============
		if (pixelationTime >= 0)
		{
			if (pixelationTime == 0) PostFXManager::GetInstance().SetPixelationEnabled(false);

			pixelationTime--;
		}

		// ============ Resize ============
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
				WindowsEngine::GetInstance().RandomResize();
			}
		}

		// ============ RainbowOutline ============
		if (timeRainbowOutline >= 0)
		{
			float blurLevel = 1.0f * (cos(timeRainbowOutline / 100.0f * 2.0f * XM_PI) + 0.8f);
			blurLevel = blurLevel < 0.0f ? 0.0f : blurLevel;

			PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(blurLevel);

			if (timeRainbowOutline == 0)
			{
				PostFXManager::GetInstance().SetRainbowOutlineEnabled(false);
				PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(0);
			}
			timeRainbowOutline--;
		}

		// ============ Night ============
		if (timeNight >= 0)
		{
			if (timeNight == 0) {
				LightManager::GetInstance().Day();
				PostFXManager::GetInstance().SetBloomEnabled(false);
				WindowsEngine::GetInstance().SetNight(false);
			}
			timeNight--;
		}

		// ============ Boost ============
		if (timeBoost >= 0)
		{
			PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(1.0f * timeBoost / BOOST_BLUR_DURATION);
			timeBoost--;
		}

		// ============ SuperBoost ============
		if (timeSuperBoost >= 0)
		{
			PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(2.0f * timeSuperBoost / BOOST_BLUR_DURATION);
			timeSuperBoost--;
		}

		// ============ SuperSuperBoost ============
		if (timeSuperSuperBoost >= 0)
		{
			PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(3.0f * timeSuperSuperBoost / BOOST_BLUR_DURATION);
			timeSuperSuperBoost--;
		}
	}
} // namespace RocketRace
