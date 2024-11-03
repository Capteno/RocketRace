#pragma once

#include "CDIManipulateur.h"
#include "Camera.h"
#include "VehiculeCamera.h"
#include "Constantes.h"

class CameraManager
{
private:
	static bool isVKeyPreviouslyPressed;
	static ECameraType lastCamera;
public:
	CameraManager() = default;
	static void HandleChangementCamera(CDIManipulateur& inputManager, ECameraType* pCurrentTypeCamera);
	static void HandleDeplacementpFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
	static void HandleRotationpFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
	static void HandleDeplacementpLevelCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);

	static void HandleRotationpFreeCamera(CDIManipulateur& inputManager, Camera* pCamera);

	// A FAIRE : Réduire le nombre de paramètres de ces fonctions avec une struct
	static void InitCameras(Camera* pFreeCamera, Camera* pLevelCamera, VehiculeCamera* pFirstPersonCamera, VehiculeCamera* pThirdPersonCamera, VehiculeCamera* pBackCamera, float width, float height, PxRigidDynamic* pPhysXVehicule);
	static void HandleCameras(CDIManipulateur& inputManager, ECameraType* pCurrentTypeCamera, Camera* pFreeCamera, Camera* pLevelCamera, VehiculeCamera* pFirstPersonCamera, VehiculeCamera* pThirdPersonCamera, VehiculeCamera* pBackCamera, double tempsEcoule);
};