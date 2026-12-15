#pragma once
#include "Light/Light.h"

namespace RocketRace
{
	class SpotTunnel : public Light
	{
	private:
		float deviationAngle = 0.0f;
		int time = 0;

		// Allumage progressif à l'entrée et à la sortie du tunnel
		int timeDelay = 0;
		int delay = 0;
		bool isOn = false;

		DirectX::XMVECTOR GetColor() const noexcept;

	public:
		// ===== Cycle de vie =====
		SpotTunnel() = default;
		~SpotTunnel() = default;

		void Init(float angle, int timeInit, int newDelay);
		void Update();

		// ===== Accesseurs =====
		void SetTimeDelay(int value) noexcept { timeDelay = value; }
	};
} // namespace RocketRace