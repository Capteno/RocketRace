#pragma once

#include <chrono>

namespace RocketRace
{
	class Chronometer
	{
	private:
		std::chrono::high_resolution_clock::time_point start_time;
		std::chrono::high_resolution_clock::time_point pause_time;
		std::chrono::duration<float> pause_duration = std::chrono::duration<float>();
		bool isRunning = false;

		Chronometer() = default;
		~Chronometer() = default;
		Chronometer(const Chronometer&) = delete;
		Chronometer& operator=(const Chronometer&) = delete;

	public:
		static Chronometer& GetInstance() noexcept;
		void Start() noexcept;
		void Pause() noexcept;
		void Resume() noexcept;
		float Stop() noexcept;
		float Elapsed() noexcept;
	};
} // namespace RocketRace
