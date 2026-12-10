#pragma once
#include "Core/WindowsEngine.h"
#include "Utils/Chronometer.h"

#include <functional>

namespace RocketRace
{
	inline std::function<void()> pauseAction = []() noexcept {
		switch (WindowsEngine::GetInstance().GetGameState()) {
			case GameState::Game:
				WindowsEngine::GetInstance().SetGameState(GameState::Pause);
				Chronometer::GetInstance().Pause();
				break;

			case GameState::Pause:
				WindowsEngine::GetInstance().SetGameState(GameState::Game);
				Chronometer::GetInstance().Resume();
				break;

			default:
				break;
		}
	};

	inline std::function<void()> restartAction = []() {
		BonusMalusManager::GetInstance().Reset();
		BonusMalusManager::GetInstance().Update();

		SpaceManager::GetInstance().RestartGame();
		WindowsEngine::GetInstance().SetGameState(GameState::Countdown);

		CameraManager::GetInstance().ResetToThirdPersonCamera();

		LightManager::GetInstance().Restart();

		AudioManager::GetInstance().OnPlay(true);
		AudioManager::GetInstance().PlayLoadedEvent("event:/Event/321");
		AudioManager::GetInstance().PlayLoadedEvent("event:/Event/DecaleGo");

		UIManager::GetInstance().ResetCountdown();
		UIManager::GetInstance().ResetTimeHalfTurn();
	};

	inline std::function<void()> quitAction = []() noexcept {
		WindowsEngine::GetInstance().Quit();
	};

	inline std::function<void()> fullScreenAction = []() {
		WindowsEngine::GetInstance().ChangeFullScreen();
	};

	inline std::function<void()> playAction = []() {
		WindowsEngine::GetInstance().SetGameState(GameState::Countdown);
		AudioManager::GetInstance().PlayLoadedEvent("event:/Event/321");
	};

	inline std::function<void()> volumeUpAction = []() {
		AudioManager::GetInstance().PlayLoadedEvent("event:/Menu/Volume");
		AudioManager::GetInstance().RaiseVolume();
	};

	inline std::function<void()> volumeDownAction = []() {
		AudioManager::GetInstance().PlayLoadedEvent("event:/Menu/Volume");
		AudioManager::GetInstance().DecreaseVolume();
	};
} // namespace RocketRace
