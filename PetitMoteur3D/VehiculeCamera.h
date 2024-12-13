#pragma once

#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"

#include "Camera.h"
#include "Constantes.h"

#include "PhysXManager.h"

using namespace physx;

class VehiculeCamera : public Camera, public PhysXDynamicObject
{
private:
	PxRigidBody* vehicule;

	bool isContact = false;
	PxVec3 updatedPosition = { 0.0f, 0.0f, 0.0f };

public:
	VehiculeCamera() = default;

	~VehiculeCamera() {
		vehicule = nullptr;
	}
	
	void Init(float largeur, float hauteur, ECameraType camType, PxRigidBody* _vehicule);

	void InitPhysXCamera();

	void Update();

	PxTransform GetTransformCamera();
	PxTransform GetTransformCameraBrusque();

	bool IsContact() { return isContact; }
	PxVec3 GetUpdatedPosition() { return updatedPosition; }

	void SetIsContact(bool value) { isContact = value; }
	void SetUpdatedPosition(PxVec3 value) { updatedPosition = value; }
};