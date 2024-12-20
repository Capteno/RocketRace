#pragma once

#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"

#include "Camera.h"
#include "Constantes.h"

#include "PhysXManager.h"

using namespace physx;

class VehiculeCamera : public Camera
{
private:
	PxRigidBody* vehicule;

	enum Repere {
		Vehicule,
		Vitesse,
	};

	bool isContact = false;
	PxVec3 updatedPosition = { 0.0f, 0.0f, 0.0f };

	bool isBrusque = false;

	Repere repere = Vehicule;

	float camSpeed = 0.15f;

public:
	VehiculeCamera() = default;

	~VehiculeCamera() { vehicule = nullptr; }
	
	void Init(float largeur, float hauteur, ECameraType camType, PxRigidBody* _vehicule);

	void Update(bool instant = false);

	PxTransform GetTransformCamera();

	PxTransform GetTransformCameraBrusque();
	PxTransform GetTransformCameraSmooth(PxTransform transformCamera);

	void SetIsContact(bool value) { isContact = value; }
	void SetUpdatedPosition(PxVec3 value) { updatedPosition = value; }
	void SetStart();

	void SetCamSpeed(float value) { camSpeed = value; }
};