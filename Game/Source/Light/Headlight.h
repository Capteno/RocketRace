#pragma once
#include "Light/Light.h"

namespace RocketRace
{
	class Headlight : public Light
	{
	public:
		enum Side
		{
			LEFT_SIDE,
			RIGHT_SIDE
		};

	private:
		Side type = Side::LEFT_SIDE;
		float deviationAngle = 0.0f;

	public:
		Headlight() = default;
		~Headlight() = default;

		void Init(Side type);
		void Update();
	};
} // namespace RocketRace
