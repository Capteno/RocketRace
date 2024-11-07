#pragma once

#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"

#include "Objet3D.h"
#include "RenderManager.h"
#include "PhysicsManager.h"
#include "DispositifD3D11.h"

#include <vector>
#include <memory>

using namespace PM3D;
using namespace physx;

class GameObject
{
protected:
	PxTransform transform;
	XMMATRIX scale;

public:
	virtual void Update() {};
	PxTransform getTransform() { return transform; };
	void ComputeScale(float x, float y, float z) {
		scale = XMMatrixScaling(x,y,z);
	}
};

