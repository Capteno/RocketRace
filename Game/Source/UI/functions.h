#pragma once
#include "Core/Engine.h"
#include "Core/WindowsEngine.h"
#include "Utils/Chronometer.h"

#include <functional>

namespace RocketRace
{
	static std::function<void()> f_void = []() {};

	static std::function<void()> f_pause = []() noexcept {
		switch (WindowsEngine::GetInstance().GetGameState()) {

			case GAME:
				WindowsEngine::GetInstance().SetGameState(PAUSE);
				Chronometer::GetInstance().Pause();
				break;

			case PAUSE:
				WindowsEngine::GetInstance().SetGameState(GAME);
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
		WindowsEngine::GetInstance().SetGameState(COUNTDOWN);

		CameraManager::GetInstance().ResetToThirdPersonCamera();

		LightManager::GetInstance().Restart();

		AudioManager::GetInstance().OnPlay(true);
		AudioManager::GetInstance().PlayLoadedEvent("event:/Event/321");
		AudioManager::GetInstance().PlayLoadedEvent("event:/Event/DecaleGo");

		UIManager::GetInstance().ResetCountdown();
		UIManager::GetInstance().ResetTimeHalfTurn();
	};

	static std::function<void()> f_quit = []() noexcept {
		WindowsEngine::GetInstance().Quit();
	};

	static std::function<void()> f_fullscreen = []() {
		WindowsEngine::GetInstance().ChangeFullScreen();
	};

	static std::function<void()> f_play = []() {
		WindowsEngine::GetInstance().SetGameState(COUNTDOWN);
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
} // namespace RocketRace
