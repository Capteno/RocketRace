#ifndef PROFILER_H
#define PROFILER_H

#include <chrono>
#include <iostream>
#include <unordered_map>
#include <string>


struct Profiler {
private:
	Profiler() = default;
	~Profiler() = default;

	Profiler(const Profiler&) = delete;
	Profiler& operator=(const Profiler&) = delete;

	std::unordered_map<std::string, std::chrono::time_point<std::chrono::high_resolution_clock>> startTimes;
	std::unordered_map<std::string, float > durations;

public:
	static Profiler& GetInstance() {
		static Profiler instance;
		return instance;
	}

	void Start(const std::string& id) {
		startTimes[id] = std::chrono::high_resolution_clock::now();
	}

	void End(const std::string& id) {
		auto endTime = std::chrono::high_resolution_clock::now();
		durations[id] = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTimes[id]).count() / 1000.0f;
	}

	std::unordered_map<std::string, float >& GetDurations() {
		return durations;
	}
};

struct Profil {
	const char* name;

	Profil(const char* name) : name(name) {
		Profiler::GetInstance().Start(name);
	}

	~Profil() {
		Profiler::GetInstance().End(name);
	}
};

#define PROFILE_BEGIN(id) \
Profiler::GetInstance().Start(id);

#define PROFILE_END(id) \
Profiler::GetInstance().End(id);

#define PROFILE(id) \
Profil profil(id);


#endif // PROFILER_H
