#pragma once
#include "Light/Light.h"

namespace RocketRace
{
	class ProjTunnel : public Light
	{
	private:
		float deviationAngle = 0.0f;

	public:
		ProjTunnel() = default;
		~ProjTunnel() = default;

		void Init(float angle);
		void Update();
	};
} // namespace RocketRace
