#pragma once

#include "Camera.h"
#include "VehiculeCamera.h"

struct SCameraData {
	Camera*			pFreeCamera = new Camera();							// Camera de debug
	Camera*			pLevelCamera = new Camera();						// Caméra vu de dessus
	VehiculeCamera* pFirstPersonCamera = new VehiculeCamera();			// First Person Camera
	VehiculeCamera* pThirdPersonCamera = new VehiculeCamera();			// Third Person Camera
	VehiculeCamera* pBackCamera = new VehiculeCamera();					// Camera regardant derrière le véhicule
	ECameraType		currentTypeCamera = THIRD_PERSON;
};