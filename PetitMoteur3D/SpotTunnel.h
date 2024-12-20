#pragma once
#include "Light.h"

class SpotTunnel : public Light
{
private:
	float deviationAngle;
	XMVECTOR color;
	int time;

	int timeDelay;
	int delay;
	bool isOn = false;

public:
	SpotTunnel() = default;
	~SpotTunnel() = default;

	void Init(float angle, int timeInit, int _delay);
	void Update();
	XMVECTOR GetColor();
	void SetTimeDelay(int value) { timeDelay = value; }
};