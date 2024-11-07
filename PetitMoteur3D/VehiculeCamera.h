#pragma once

#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"

#include "Camera.h"
#include "Constantes.h"

#include "PhysicsManager.h"

using namespace physx;

class VehiculeCamera : public Camera, public PhysXDynamicObject
{
private:
	PxRigidDynamic* vehicule;

public:
	VehiculeCamera() = default;																																		 
	VehiculeCamera(const XMVECTOR& position_in, const XMVECTOR& direction_in, const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType) = delete;
	void Init(const XMVECTOR& position_in, const XMVECTOR& direction_in, const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType) = delete;

	VehiculeCamera(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidDynamic* _vehicule);
	void Init(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidDynamic* _vehicule);
	void InitPhysXCamera(PxVec3 pxVecPos, PxVec3 pxVecDir, ECameraType camType);

	void Update(ECameraType camType);

	void GetPosDirCamera(PxVec3* pxVecPos, PxVec3* pxVecDir, ECameraType camType);
};