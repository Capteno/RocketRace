#pragma once

#include "PxPhysicsAPI.h"
#include "Objet3D.h"

#include <vector>

using namespace PM3D;
using namespace physx;

class GameObject
{
protected:
	std::vector<float> position;
	std::vector<float> rotation;
	std::vector<float> scale;

public:
	GameObject();
	~GameObject();

	virtual void Update() = 0;
};

