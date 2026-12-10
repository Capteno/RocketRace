#pragma once
#include "Light/Light.h"

namespace RocketRace
{
	class TunnelFloodlight : public Light
	{
	private:
		float deviationAngle = 0.0f;

	public:
		TunnelFloodlight() = default;
		~TunnelFloodlight() = default;

		void Init(float angle);
		void Update();
	};
} // namespace RocketRace
