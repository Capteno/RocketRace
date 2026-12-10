#pragma once

#include "Utils/Singleton.h"

#include <chrono>

namespace RocketRace
{
	class Chronometer : public Singleton<Chronometer>
	{
	private:
		std::chrono::high_resolution_clock::time_point startTime;
		std::chrono::high_resolution_clock::time_point pauseTime;
		std::chrono::duration<float> pauseDuration = std::chrono::duration<float>();
		bool isRunning = false;

	public:
		void Start() noexcept;
		void Pause() noexcept;
		void Resume() noexcept;
		float Stop() noexcept;
		float Elapsed() noexcept;
	};
} // namespace RocketRace
