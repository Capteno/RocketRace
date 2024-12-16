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
	timeResize = 361;
	isFullScreen = MoteurWindows::GetInstance().GetFullScreenState();
	MoteurWindows::GetInstance().GetDispositif()->GetSwapChain()->SetFullscreenState(false, nullptr);
}

void BonusMalusManager::pixelisation()
{
	timePixelisation = 60;
	PostFXManager::GetInstance().SetPixelisation(true);
}

void BonusMalusManager::colorEffect()
{
	timeColorEffect = 60;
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
				int aaa = 0;
			}


			if (isFullScreen) {
				MoteurWindows::GetInstance().GetDispositif()->GetSwapChain()->SetFullscreenState(true, nullptr);
			}
		}
		else if (timeResize % 60 == 0)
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