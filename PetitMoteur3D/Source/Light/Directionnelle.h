#pragma once
#include "Light/Light.h"

class Directionnelle : public Light
{
public:
	Directionnelle() = default;
	~Directionnelle() = default;

	void Init(XMVECTOR dir, XMVECTOR position, XMVECTOR ambient, XMVECTOR diffuse, XMVECTOR specular);
	void Update(XMVECTOR cameraPos, XMVECTOR cameraDir);
};