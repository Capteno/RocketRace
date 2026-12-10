#pragma once
#include "Light/Light.h"

namespace RocketRace
{
	class SpotTunnel : public Light
	{
	private:
		float deviationAngle = 0.0f;
		DirectX::XMVECTOR color = DirectX::XMVECTOR();
		int time = 0;

		int timeDelay = 0;
		int delay = 0;
		bool isOn = false;

	public:
		SpotTunnel() = default;
		~SpotTunnel() = default;

		void Init(float angle, int timeInit, int newDelay);
		void Update();
		DirectX::XMVECTOR GetColor() const noexcept;
		void SetTimeDelay(int value) noexcept { timeDelay = value; }
	};
} // namespace RocketRace
