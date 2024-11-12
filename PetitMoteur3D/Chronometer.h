#pragma once

#include <chrono>

class Chronometer
{
private:
	std::chrono::high_resolution_clock::time_point start_time;
	bool isRunning = false;

	Chronometer() = default;
	~Chronometer() = default;
	Chronometer(const Chronometer&) = delete;
	Chronometer& operator=(const Chronometer&) = delete;

public:
	static Chronometer& GetInstance();
	void Start();
	double Stop();
	double Elapsed();
};