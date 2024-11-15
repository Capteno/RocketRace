#pragma once

#include "PxPhysicsAPI.h"
#include "../../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../../physx/snippets/snippetcommon/SnippetPVD.h"

#include "../Objet3D.h"

#include "../Dispositif/DispositifD3D11.h"

#include <vector>
#include <memory>

using namespace PM3D;
using namespace physx;

class GameObject {

public:
	virtual void Update() {};
};

