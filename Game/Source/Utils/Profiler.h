#pragma once

#include <chrono>
#include <string>
#include <unordered_map>

namespace RocketRace
{
	struct Profiler {
	private:
		Profiler() noexcept = default;
		~Profiler() = default;

		Profiler(const Profiler&) = delete;
		Profiler& operator=(const Profiler&) = delete;

		std::unordered_map<std::string, std::chrono::time_point<std::chrono::high_resolution_clock>> startTimes;
		std::unordered_map<std::string, float > durations;

	public:
		static Profiler& GetInstance() noexcept {
			static Profiler instance;
			return instance;
		}

		void Start(const std::string& id) {
			startTimes[id] = std::chrono::high_resolution_clock::now();

			if (durations.find(id) == durations.end())
				durations[id] = 0.0f;
		}

		void End(const std::string& id) {
			const auto endTime = std::chrono::high_resolution_clock::now();
			durations[id] = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTimes[id]).count() / 1000.0f;
		}

		void End_Add(const std::string& id) {
			const auto endTime = std::chrono::high_resolution_clock::now();
			durations[id] += std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTimes[id]).count() / 1000.0f;
		}

		std::unordered_map<std::string, float >& GetDurations() noexcept {
			return durations;
		}
	};

	struct Profile {
		const char* name;

		Profile(const char* name) : name(name) {
			Profiler::GetInstance().Start(name);
		}

		~Profile() {
			Profiler::GetInstance().End(name);
		}
	};

	struct Profile_Add {
		const char* name;

		Profile_Add(const char* name) : name(name) {
			Profiler::GetInstance().Start(name);
		}

		~Profile_Add() {
			Profiler::GetInstance().End_Add(name);
		}
	};

	#define PROFILE_BEGIN(id) \
	Profiler::GetInstance().Start(id);

	#define PROFILE_END(id) \
	Profiler::GetInstance().End(id);

	#define PROFILE(id) \
	Profile profile(id);

	#define PROFILE_ADD_BEGIN(id) \
	Profiler::GetInstance().Start(id);

	#define PROFILE_ADD_END(id) \
	Profiler::GetInstance().End_Add(id);

	#define PROFILE_ADD(id) \
	Profile_Add profile_add(id);
} // namespace RocketRace
