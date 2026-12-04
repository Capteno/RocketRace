#pragma once
#include "Light/Light.h"

namespace PM3D
{
	class Headlight : public Light
	{
	public:
		enum Cote
		{
			GAUCHE,
			DROITE
		};

	private:
		Cote type = Cote::GAUCHE;
		float deviationAngle = 0.0f;

	public:
		Headlight() = default;
		~Headlight() = default;

		void Init(Cote type);
		void Update();
	};
} // namespace PM3D
