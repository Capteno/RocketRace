#include "stdafx.h"
#include "PostFXManager.h"
#include "MoteurWindows.h"
#include "BonusMalusManager.h"


void BonusMalusManager::Init()
{
	timePixelisation	= -1;
	timeResize			= -1;
	timeColorEffect		= -1;
	timeBoost			= -1;
	timeSuperBoost		= -1;
	timeNight			= -1;
}
void BonusMalusManager::Reset()
{
	if (timePixelisation >= 0)	timePixelisation	= 0;
	if (timeResize >= 1)		timeResize			= 1;
	if (timeColorEffect >= 0)	timeColorEffect		= 0;
	if (timeBoost >= 0)			timeBoost			= 0;
	if (timeSuperBoost >= 0)	timeSuperBoost		= 0;
	if (timeNight >= 0)			timeNight			= 0;
}


void BonusMalusManager::Resize()
{
	if (timeResize == -1) {
		isFullScreen = MoteurWindows::GetInstance().GetFullScreenState();

		RECT rc;
		GetWindowRect(MoteurWindows::GetInstance().GetHWND(), &rc);
		previousPosX = rc.left;
		previousPosY = rc.top;
		previousWidth = rc.right - rc.left;
		previousHeight = rc.bottom - rc.top;

		UIManager::GetInstance().HideAllUI();
	}
	timeResize = RESIZE_DURATION;
}

void BonusMalusManager::Pixelisation()
{
	timePixelisation = BONUS_MALUS_DURATION;
	PostFXManager::GetInstance().SetPixelisation(true);
}

void BonusMalusManager::ColorEffect()
{
	timeColorEffect = BONUS_MALUS_DURATION;
	PostFXManager::GetInstance().SetInvColor(true);
}

void BonusMalusManager::Night()
{
	timeNight = BONUS_MALUS_DURATION;
	LightManager::GetInstance().Night();
	PostFXManager::GetInstance().SetBloom(true);
	MoteurWindows::GetInstance().SetIsNight(true);
}

void BonusMalusManager::Boost()
{
	timeBoost = BOOST_BLUR_DURATION;
	VehicleManager::GetInstance().GetVehicle()->SetIsTakingBoost(true);
}

void BonusMalusManager::SuperBoost()
{
	timeSuperBoost = BOOST_BLUR_DURATION;
	VehicleManager::GetInstance().GetVehicle()->SetIsTakingSuperBoost(true);
}

void BonusMalusManager::SuperSuperBoost()
{
	timeSuperSuperBoost = BOOST_BLUR_DURATION;
	VehicleManager::GetInstance().GetVehicle()->SetIsTakingSuperSuperBoost(true);
}

void BonusMalusManager::Update()
{
	// ============ Pixelisation ============
	if (timePixelisation >= 0)
	{
		if (timePixelisation == 0) PostFXManager::GetInstance().SetPixelisation(false);

		timePixelisation--;
	}

	// ============ Resize ============
	if (timeResize >= 0)
	{
		timeResize--;

		if (timeResize > 0 && MoteurWindows::GetInstance().GetFullScreenState() == true) {
			MoteurWindows::GetInstance().GetDispositif()->GetSwapChain()->SetFullscreenState(false, nullptr);
		}

		if (timeResize == 0) {
			if (isFullScreen) {
				MoteurWindows::GetInstance().GetDispositif()->GetSwapChain()->SetFullscreenState(true, nullptr);
			}
			else {
				MoteurWindows::GetInstance().SetResize(previousPosX, previousPosY, previousWidth, previousHeight);
			}
			UIManager::GetInstance().ShowAllUI();
		}
		else if (timeResize % RESIZE_INTERVAL == 0)
		{
			MoteurWindows::GetInstance().RandomResize();
		}
	}

	// ============ ColorEffect ============
	if (timeColorEffect >= 0)
	{
		float blurLevel = 1.0f * (cos(timeColorEffect / 100.0f * 2.0f * XM_PI) + 0.8f);
		blurLevel = blurLevel < 0.0f ? 0.0f : blurLevel;

		PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(blurLevel);
		
		if (timeColorEffect == 0)
		{
			PostFXManager::GetInstance().SetInvColor(false);
			PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(0);
		}
		timeColorEffect--;
	}

	// ============ Night ============
	if (timeNight >= 0)
	{
		if (timeNight == 0) {
			LightManager::GetInstance().Day();
			PostFXManager::GetInstance().SetBloom(false);
			MoteurWindows::GetInstance().SetIsNight(false);
		}
		timeNight--;
	}

	// ============ Boost ============
	if (timeBoost >= 0)
	{
		PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(timeBoost / (float)BOOST_BLUR_DURATION);
		timeBoost--;
	}

	// ============ SuperBoost ============
	if (timeSuperBoost >= 0)
	{
		PostFXManager::GetInstance().GetRadialBlurPostFX().get()->SetBlurLevel(2 * timeSuperBoost / (float)BOOST_BLUR_DURATION);
		timeSuperBoost--;
	}
}