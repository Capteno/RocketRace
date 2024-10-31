#pragma once

#include "PxPhysicsAPI.h"

#include "Objet3D.h"
#include "DispositifD3D11.h"
#include "CBlocEffet1.h"

#include <vector>
#include <memory>

using namespace PM3D;
using namespace physx;

class GameObject
{
protected:
	PxTransform transform;
	//std::vector<float> scale;

public:
	virtual void Update() = 0;
};

