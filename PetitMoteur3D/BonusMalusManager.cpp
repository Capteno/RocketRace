#include "stdafx.h"
#include "PostFXManager.h"
#include "MoteurWindows.h"
#include "BonusMalusManager.h"


void BonusMalusManager::init()
{
	timePixelisation = -1;
	timeResize = -1;
	timeColorEffect = -1;
}


void BonusMalusManager::resize()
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
	timeResize = BONUS_MALUS_DURATION/2;
	MoteurWindows::GetInstance().GetDispositif()->GetSwapChain()->SetFullscreenState(false, nullptr);
}

void BonusMalusManager::pixelisation()
{
	timePixelisation = BONUS_MALUS_DURATION;
	PostFXManager::GetInstance().SetPixelisation(true);
}

void BonusMalusManager::colorEffect()
{
	timeColorEffect = BONUS_MALUS_DURATION;
	PostFXManager::GetInstance().SetInvColor(true);
}



void BonusMalusManager::update()
{
	if (timePixelisation >= 0)
	{
		timePixelisation--;
		if (timePixelisation == 0)
		{
			PostFXManager::GetInstance().SetPixelisation(false);
		}
	}


	if (timeResize >= 0)
	{
		timeResize--;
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


	if (timeColorEffect >= 0)
	{
		timeColorEffect--;
		if (timeColorEffect == 0)
		{
			PostFXManager::GetInstance().SetInvColor(false);
		}
	}
}