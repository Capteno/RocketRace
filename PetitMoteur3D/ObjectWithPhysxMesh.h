#pragma once

#include "GameObject.h"

class ObjectWithPhysxMesh : public GameObject
{
	CObjet3D* mesh;
	PxRigidBody* rigidBody;

public:
	virtual void Update();
};

