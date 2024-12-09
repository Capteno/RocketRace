#pragma once
#include "Light.h"

class Headlight : public Light
{
public:
	enum Cote
	{
		GAUCHE,
		DROITE
	};

private:
	Cote type;
	float deviationAngle;

public:
	Headlight() = default;
	~Headlight() = default;

	void Init(Cote type);
	void Update();
};