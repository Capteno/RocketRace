#pragma once

#include "GameObject.h"

class ObjectWithMesh : public GameObject
{
	CObjet3D* mesh;

public :
	virtual void Update();
};

