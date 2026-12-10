#include "stdafx.h"
#include "Utils/Chronometer.h"

#include <chrono>

namespace RocketRace
{
	void Chronometer::Start() noexcept {
		startTime = std::chrono::high_resolution_clock::now();
		pauseDuration = std::chrono::duration<float>(0);
		isRunning = true;
	}
	void Chronometer::Pause() noexcept {
		if (isRunning) {
			pauseTime = std::chrono::high_resolution_clock::now();
			isRunning = false;
		}
	}
	void Chronometer::Resume() noexcept {
		if (!isRunning) {
			const auto resumeTime = std::chrono::high_resolution_clock::now();
			pauseDuration += resumeTime - pauseTime;
			isRunning = true;
		}
	}

	float Chronometer::Stop() noexcept {
		if (isRunning) {
			const auto endTime = std::chrono::high_resolution_clock::now();
			const std::chrono::duration<float> duration = endTime - startTime - pauseDuration;
			isRunning = false;
			return duration.count();
		}
		return 0.0;
	}

	float Chronometer::Elapsed() noexcept {
		if (isRunning) {
			const auto currentTime = std::chrono::high_resolution_clock::now();
			const std::chrono::duration<float> duration = currentTime - startTime - pauseDuration;
			return duration.count();
		}
		else {
			const std::chrono::duration<float> duration = pauseTime - startTime - pauseDuration;
			return duration.count();
		}
	}
} // namespace RocketRace
