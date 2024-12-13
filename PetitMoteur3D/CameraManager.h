#pragma once

#include "InputManager.h"
#include "Camera.h"
#include "VehiculeCamera.h"
#include "Constantes.h"
#include "SelectedView.h"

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

    ECameraType     currentTypeCamera = THIRD_PERSON;
    ECameraType     lastCamera = THIRD_PERSON;
	Camera*         pCurrentCamera = pThirdPersonCamera;
	VehiculeCamera* pCurrentVehiculeCamera = pThirdPersonCamera;
	Camera*         pLastCamera = pThirdPersonCamera;

    bool isVKeyPreviouslyPressed = false;
    bool seeFrustrumCulling = false;

    std::vector<XMFLOAT4> planes;

    SSelectedView::Enum SelectedView = SSelectedView::CURRENT_VIEW;

public:
    // Accès à l'instance Singleton
    static CameraManager& GetInstance() {
        static CameraManager instance;  // Instanciation paresseuse (lors du premier appel)
        return instance;
    }

    // Méthodes d'accès aux caméras
    Camera*         GetFreeCamera()             { return pFreeCamera; }
    VehiculeCamera* GetLevelCamera()            { return pLevelCamera; }
    VehiculeCamera* GetFirstPersonCamera()      { return pFirstPersonCamera; }
    VehiculeCamera* GetThirdPersonCamera()      { return pThirdPersonCamera; }
    VehiculeCamera* GetBackCamera()             { return pBackCamera; }
    ECameraType     GetCurrentCameraType()      { return currentTypeCamera; }
	Camera*         GetCurrentCamera()          { return pCurrentCamera; }
	VehiculeCamera* GetCurrentVehiculeCamera()  { return pCurrentVehiculeCamera; }

    XMMATRIX GetCurrentMatViewProj();

	void SetSelectedView(SSelectedView::Enum view) { SelectedView = view; }

    PxRigidActor* GetCameraToRemove(); // Permets de connaître la caméra qu'il faut retirer des objets de la scène de PhysX

    float GetWidth() { return width; }
    float GetHeight() { return height; }

	bool GetSeeFrustrumCulling() { return seeFrustrumCulling; }
	void SetSeeFrustrumCulling(bool _boolean) { seeFrustrumCulling = _boolean; }

    // Gestion des caméras
    void HandleChangementCamera();
    void HandleContactsCamera();
    void HandleDeplacementFreeCamera(const double TempsEcoule);
    void HandleRotationKeyboardFreeCamera(const double TempsEcoule);
    void HandleRotationMouseFreeCamera();

    // Initialisation des caméras
    void Init();
    void HandleCameras(double tempsEcoule);
    void ResetToThirdPersonCamera();
    void UpdateSize();
	void UpdateSize(float width, float height);

	void Cleanup() {

		if (pFreeCamera) {
			delete pFreeCamera;
			pFreeCamera = nullptr;
		}

		if (pLevelCamera) {
			delete pLevelCamera;
			pLevelCamera = nullptr;
		}

		if (pFirstPersonCamera) {
			delete pFirstPersonCamera;
			pFirstPersonCamera = nullptr;
		}

		if (pThirdPersonCamera) {
			delete pThirdPersonCamera;
			pThirdPersonCamera = nullptr;
		}

		if (pBackCamera) {
			delete pBackCamera;
			pBackCamera = nullptr;
		}
	}

    //frustrum
    void ExtractFrustumPlanes(XMMATRIX viewProjMatrix);
    bool IsObjectInFrustrum(BoundingBox* boundingBox);
};
