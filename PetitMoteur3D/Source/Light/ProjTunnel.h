#pragma once
#include "Light/Light.h"

namespace PM3D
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
} // namespace PM3D
