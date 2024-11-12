#include "stdafx.h"
#include "Chronometer.h"

Chronometer& Chronometer::GetInstance() {
	static Chronometer instance;
	return instance;
}

void Chronometer::Start() {
	start_time = std::chrono::high_resolution_clock::now();
	pause_duration = std::chrono::duration<double>(0);
	isRunning = true;
}
void Chronometer::Pause() {
	if (isRunning) {
		pause_time = std::chrono::high_resolution_clock::now();
		isRunning = false;
	}
}
void Chronometer::Resume() {
	if (!isRunning) {
		const auto resume_time = std::chrono::high_resolution_clock::now();
		pause_duration += resume_time - pause_time;
		isRunning = true;
	}
}

double Chronometer::Stop() {
	if (isRunning) {
		const auto end_time = std::chrono::high_resolution_clock::now();
		const std::chrono::duration<double> duration = end_time - start_time - pause_duration;
		isRunning = false;
		return duration.count();
	}
	return 0.0;
}

double Chronometer::Elapsed() {
	if (isRunning) {
		const auto current_time = std::chrono::high_resolution_clock::now();
		const std::chrono::duration<double> duration = current_time - start_time - pause_duration;
		return duration.count();
	}
	else {
		const std::chrono::duration<double> duration = pause_time - start_time - pause_duration;
		return duration.count();
	}
	return 0.0;
}