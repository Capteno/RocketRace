#pragma once

#include "GameObject.h"

class ObjectWithPhysx : public GameObject
{
	PxRigidBody* rigidBody;

public:
	virtual void Update();
};

