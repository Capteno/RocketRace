#include "stdafx.h"
#include "Utils/Chronometer.h"

#include <chrono>

namespace RocketRace
{
	Chronometer& Chronometer::GetInstance() noexcept {
		static Chronometer instance;
		return instance;
	}

	void Chronometer::Start() noexcept {
		start_time = std::chrono::high_resolution_clock::now();
		pause_duration = std::chrono::duration<float>(0);
		isRunning = true;
	}
	void Chronometer::Pause() noexcept {
		if (isRunning) {
			pause_time = std::chrono::high_resolution_clock::now();
			isRunning = false;
		}
	}
	void Chronometer::Resume() noexcept {
		if (!isRunning) {
			const auto resume_time = std::chrono::high_resolution_clock::now();
			pause_duration += resume_time - pause_time;
			isRunning = true;
		}
	}

	float Chronometer::Stop() noexcept {
		if (isRunning) {
			const auto end_time = std::chrono::high_resolution_clock::now();
			const std::chrono::duration<float> duration = end_time - start_time - pause_duration;
			isRunning = false;
			return duration.count();
		}
		return 0.0;
	}

	float Chronometer::Elapsed() noexcept {
		if (isRunning) {
			const auto current_time = std::chrono::high_resolution_clock::now();
			const std::chrono::duration<float> duration = current_time - start_time - pause_duration;
			return duration.count();
		}
		else {
			const std::chrono::duration<float> duration = pause_time - start_time - pause_duration;
			return duration.count();
		}
	}
} // namespace RocketRace
