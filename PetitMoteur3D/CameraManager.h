#pragma once

#include "CDIManipulateur.h"
#include "Camera.h"
#include "VehiculeCamera.h"
#include "Constantes.h"

class CameraManager
{
private:
    CameraManager() = default;
    ~CameraManager() = default;

    CameraManager(const CameraManager&) = delete;
    CameraManager& operator=(const CameraManager&) = delete;

    bool isVKeyPreviouslyPressed = false;
    ECameraType lastCamera  = THIRD_PERSON;

    Camera*         pFreeCamera = new Camera();                 // Camera de debug
    Camera*         pLevelCamera = new Camera();                // Caméra vue de dessus
    VehiculeCamera* pFirstPersonCamera = new VehiculeCamera();  // First Person Camera
    VehiculeCamera* pThirdPersonCamera = new VehiculeCamera();  // Third Person Camera
    VehiculeCamera* pBackCamera = new VehiculeCamera();         // Camera regardant derrière le véhicule
    ECameraType     currentTypeCamera = THIRD_PERSON;

public:
    // Accès à l'instance Singleton
    static CameraManager& GetInstance() {
        static CameraManager instance;  // Instanciation paresseuse (lors du premier appel)
        return instance;
    }

    // Méthodes d'accès aux caméras
    Camera* GetFreeCamera() { return pFreeCamera; }
    Camera* GetLevelCamera() { return pLevelCamera; }
    VehiculeCamera* GetFirstPersonCamera() { return pFirstPersonCamera; }
    VehiculeCamera* GetThirdPersonCamera() { return pThirdPersonCamera; }
    VehiculeCamera* GetBackCamera() { return pBackCamera; }
    ECameraType GetCurrentCameraType() { return currentTypeCamera; }
    Camera* GetCurrentCamera();

    // Gestion des caméras
    void HandleChangementCamera(CDIManipulateur& inputManager);
    void HandleDeplacementFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
    void HandleRotationFreeCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
    void HandleDeplacementLevelCamera(CDIManipulateur& inputManager, Camera* pCamera, const double TempsEcoule);
    void HandleRotationFreeCamera(CDIManipulateur& inputManager, Camera* pCamera);

    // Initialisation des caméras
    void InitCameras(float width, float height, PxRigidDynamic* pPhysXVehicule);
    void HandleCameras(CDIManipulateur& inputManager, double tempsEcoule);
};
