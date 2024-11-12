#include "stdafx.h"
#include "Chronometer.h"

Chronometer& Chronometer::GetInstance() {
	static Chronometer instance;
	return instance;
}

void Chronometer::Start() {
	start_time = std::chrono::high_resolution_clock::now();
	isRunning = true;
}

double Chronometer::Stop() {
	if (isRunning) {
		const auto end_time = std::chrono::high_resolution_clock::now();
		const std::chrono::duration<double> duration = end_time - start_time;
		isRunning = false;
		return duration.count();
	}
	return 0.0;
}

double Chronometer::Elapsed() {
	if (isRunning) {
		const auto current_time = std::chrono::high_resolution_clock::now();
		const std::chrono::duration<double> duration = current_time - start_time;
		return duration.count();
	}
	return 0.0;
}