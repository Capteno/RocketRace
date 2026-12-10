#pragma once
#include "Light/Light.h"

namespace RocketRace
{
	class Headlight : public Light
	{
	public:
		enum class Side
		{
			Left,
			Right
		};

	private:
		Side side = Side::Left;
		float deviationAngle = 0.0f;

	public:
		Headlight() = default;
		~Headlight() = default;

		void Init(Side newSide);
		void Update();
	};
} // namespace RocketRace
