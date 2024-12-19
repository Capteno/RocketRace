#pragma once
#include "Light.h"

class ProjTunnel : public Light
{
private:
	float deviationAngle;

public:
	ProjTunnel() = default;
	~ProjTunnel() = default;

	void Init(float angle);
	void Update();
};