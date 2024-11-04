#pragma once

#include "CDIManipulateur.h"

#include "Camera.h"
#include "VehiculeCamera.h"

#include "Constantes.h"
#include "CameraData.h"

class CameraManager
{
private:
	static bool isVKeyPreviouslyPressed;
	static ECameraType lastCamera;
public:
	CameraManager() = default;
	static void HandleChangementCamera(CDIManipulateur& inputManager, ECameraType* pCurrentTypeCamera);
	static void HandleDeplacementFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
	static void HandleRotationFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
	static void HandleDeplacementLevelCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);

	static void HandleRotationFreeCamera(CDIManipulateur& inputManager, Camera* pCamera);

	static void InitCameras(SCameraData* cameraData, float width, float height, PxRigidDynamic* pPhysXVehicule);
	static void HandleCameras(CDIManipulateur& inputManager, SCameraData* cameraData, double tempsEcoule);
};