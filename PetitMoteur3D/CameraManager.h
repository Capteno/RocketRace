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

	static Camera*			pFreeCamera;				// Camera de debug
	static Camera*			pLevelCamera;				// Caméra vu de dessus
	static VehiculeCamera*	pFirstPersonCamera;			// First Person Camera
	static VehiculeCamera*	pThirdPersonCamera;			// Third Person Camera
	static VehiculeCamera*	pBackCamera;				// Camera regardant derrière le véhicule
	static ECameraType		currentTypeCamera;
public:
	CameraManager() = default;

	static Camera* GetFreeCamera() { return pFreeCamera; }
	static Camera* GetLevelCamera() { return pLevelCamera; }
	static Camera* GetFirstPersonCamera() { return pFirstPersonCamera; }
	static Camera* GetThirdPersonCamera() { return pThirdPersonCamera; }
	static Camera* GetBackCamera() { return pBackCamera; }
	static ECameraType GetCurrentCameraType() { return currentTypeCamera; }
	static Camera* GetCurrentCamera();

	static void HandleChangementCamera(CDIManipulateur& inputManager, ECameraType* pCurrentTypeCamera);
	static void HandleDeplacementFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
	static void HandleRotationFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
	static void HandleDeplacementLevelCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);

	static void HandleRotationFreeCamera(CDIManipulateur& inputManager, Camera* pCamera);

	static void InitCameras(float width, float height, PxRigidDynamic* pPhysXVehicule);
	static void HandleCameras(CDIManipulateur& inputManager, double tempsEcoule);
};