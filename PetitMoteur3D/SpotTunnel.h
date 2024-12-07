#pragma once
#include "Light.h"

class SpotTunnel : public Light
{
public:
	enum Tunnel
	{
		FRQC,
		QCFR
	};

private:
	Tunnel type;
	float deviationAngle;
	XMVECTOR color;
	int time;

public:
	SpotTunnel() = default;
	~SpotTunnel() = default;

	void Init(Tunnel type, float angle, int timeInit);
	void Update();
	XMVECTOR GetColor();
};