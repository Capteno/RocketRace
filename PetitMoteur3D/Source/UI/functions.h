#pragma once
#include "Core/Moteur.h"
#include "Core/MoteurWindows.h"
#include "Utils/Chronometer.h"

#include <functional>

namespace PM3D
{
	static std::function<void()> f_void = []() {};

	static std::function<void()> f_pause = []() noexcept {
		switch (MoteurWindows::GetInstance().GetGameState()) {

			case GAME:
				MoteurWindows::GetInstance().SetGameState(PAUSE);
				Chronometer::GetInstance().Pause();
				break;

			case PAUSE:
				MoteurWindows::GetInstance().SetGameState(GAME);
				Chronometer::GetInstance().Resume();
				break;

			default:
				break;
		}
	};
	static std::function<void()> f_restart = []() {
		BonusMalusManager::GetInstance().Reset();
		BonusMalusManager::GetInstance().Update();

		SpaceManager::GetInstance().RestartGame();
		MoteurWindows::GetInstance().SetGameState(COUNTDOWN);

		CameraManager::GetInstance().ResetToThirdPersonCamera();

		LightManager::GetInstance().Restart();

		AudioManager::GetInstance().OnPlay(true);
		AudioManager::GetInstance().PlayLoadedEvent("event:/Event/321");
		AudioManager::GetInstance().PlayLoadedEvent("event:/Event/DecaleGo");

		UIManager::GetInstance().ResetCountdown();
		UIManager::GetInstance().ResetTimeHalfTurn();
	};

	static std::function<void()> f_quit = []() noexcept {
		MoteurWindows::GetInstance().Quit();
	};

	static std::function<void()> f_fullscreen = []() {
		MoteurWindows::GetInstance().ChangeFullScreen();
	};

	static std::function<void()> f_play = []() {
		MoteurWindows::GetInstance().SetGameState(COUNTDOWN);
		AudioManager::GetInstance().PlayLoadedEvent("event:/Event/321");
	};

	static std::function<void()> f_volumeUp = []() {
		AudioManager::GetInstance().PlayLoadedEvent("event:/Menu/Volume");
		AudioManager::GetInstance().RaiseVolume();
	};

	static std::function<void()> f_volumeDown = []() {
		AudioManager::GetInstance().PlayLoadedEvent("event:/Menu/Volume");
		AudioManager::GetInstance().DecreaseVolume();
	};
} // namespace PM3D
