#pragma once

#include "DIManipulateur.h"
#include "Camera.h"
#include "VehiculeCamera.h"
#include "Constantes.h"

class CameraManager {
private:
    CameraManager() = default;
    ~CameraManager() = default;

    CameraManager(const CameraManager&) = delete;
    CameraManager& operator=(const CameraManager&) = delete;

    float 		   width = 1920;
    float 		   height = 1080;

    Camera*         pFreeCamera = new Camera();                 // Camera de debug
    VehiculeCamera* pLevelCamera = new VehiculeCamera();        // Caméra vue de dessus
    VehiculeCamera* pFirstPersonCamera = new VehiculeCamera();  // First Person Camera
    VehiculeCamera* pThirdPersonCamera = new VehiculeCamera();  // Third Person Camera
    VehiculeCamera* pBackCamera = new VehiculeCamera();         // Camera regardant derrière le véhicule

    bool isVKeyPreviouslyPressed = false;
    ECameraType     currentTypeCamera = THIRD_PERSON;
    ECameraType lastCamera = THIRD_PERSON;
	Camera*         pCurrentCamera = pThirdPersonCamera;
	Camera*         pLastCamera = pThirdPersonCamera;

public:
    // Accès à l'instance Singleton
    static CameraManager& GetInstance() {
        static CameraManager instance;  // Instanciation paresseuse (lors du premier appel)
        return instance;
    }

    // Méthodes d'accès aux caméras
    Camera* GetFreeCamera() { return pFreeCamera; }
    VehiculeCamera* GetLevelCamera() { return pLevelCamera; }
    VehiculeCamera* GetFirstPersonCamera() { return pFirstPersonCamera; }
    VehiculeCamera* GetThirdPersonCamera() { return pThirdPersonCamera; }
    VehiculeCamera* GetBackCamera() { return pBackCamera; }
    ECameraType GetCurrentCameraType() { return currentTypeCamera; }
	Camera* GetCurrentCamera() { return pCurrentCamera; }

    float GetWidth() { return width; }
    float GetHeight() { return height; }

    // Gestion des caméras
    void HandleChangementCamera(DIManipulateur& inputManager);
    void HandleDeplacementFreeCamera(DIManipulateur& inputManager, const double TempsEcoule);
    void HandleRotationKeyboardFreeCamera(DIManipulateur& inputManager, const double TempsEcoule);
    void HandleRotationMouseFreeCamera(DIManipulateur& inputManager);

    // Initialisation des caméras
    void InitCameras(float width, float height, PxRigidBody* pPhysXVehicule);
    void HandleCameras(DIManipulateur& inputManager, double tempsEcoule);

    void ChangeSize();
	void ChangeSize(float width, float height);
};
