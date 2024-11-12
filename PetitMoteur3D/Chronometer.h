#pragma once

#include <chrono>

class Chronometer
{
private:
	std::chrono::high_resolution_clock::time_point start_time;
	std::chrono::high_resolution_clock::time_point pause_time;
	std::chrono::duration<double> pause_duration;
	bool isRunning = false;

	Chronometer() = default;
	~Chronometer() = default;
	Chronometer(const Chronometer&) = delete;
	Chronometer& operator=(const Chronometer&) = delete;

public:
	static Chronometer& GetInstance();
	void Start();
	void Pause();
	void Resume();
	double Stop();
	double Elapsed();
};