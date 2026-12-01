#pragma once

#include "Input/InputManager.h"
#include "Camera/Camera.h"
#include "Camera/VehiculeCamera.h"
#include "Utils/Constantes.h"
#include "Camera/SelectedView.h"

class CameraManager {
private:
    CameraManager() = default;
    ~CameraManager() = default;

    CameraManager(const CameraManager&) = delete;
    CameraManager& operator=(const CameraManager&) = delete;

    float 		   width = 1920;
    float 		   height = 1080;

    Camera          freeCamera;        // Camera de debug
    VehiculeCamera  levelCamera;       // Caméra vue de dessus
    VehiculeCamera  firstPersonCamera; // First Person Camera
    VehiculeCamera  thirdPersonCamera; // Third Person Camera
    VehiculeCamera  backCamera;        // Camera regardant derrière le véhicule

    ECameraType     currentTypeCamera = THIRD_PERSON;
    ECameraType     lastCamera = THIRD_PERSON;
	Camera*         pCurrentCamera          = &thirdPersonCamera;
	VehiculeCamera* pCurrentVehiculeCamera  = &thirdPersonCamera;
	Camera*         pLastCamera             = &thirdPersonCamera;

    bool isVKeyPreviouslyPressed = false;
    bool seeFrustrumCulling = false;

    std::vector<XMFLOAT4> planes;

    SSelectedView::Enum SelectedView = SSelectedView::CURRENT_VIEW;

public:
    static CameraManager& GetInstance() {
        static CameraManager instance;
        return instance;
    }

    // Méthodes d'accès aux caméras
    Camera&         GetFreeCamera() noexcept             { return freeCamera; }
    VehiculeCamera& GetLevelCamera() noexcept            { return levelCamera; }
    VehiculeCamera& GetFirstPersonCamera() noexcept      { return firstPersonCamera; }
    VehiculeCamera& GetThirdPersonCamera() noexcept      { return thirdPersonCamera; }
    VehiculeCamera& GetBackCamera() noexcept             { return backCamera; }
    ECameraType     GetCurrentCameraType() noexcept      { return currentTypeCamera; }
	Camera*         GetCurrentCamera() noexcept          { return pCurrentCamera; }
	VehiculeCamera* GetCurrentVehiculeCamera() noexcept  { return pCurrentVehiculeCamera; }

    XMMATRIX GetCurrentMatViewProj();

	void SetSelectedView(SSelectedView::Enum view) noexcept { SelectedView = view; }

    float GetWidth() const noexcept { return width; }
    float GetHeight() const noexcept { return height; }

	bool GetSeeFrustrumCulling() const noexcept { return seeFrustrumCulling; }
	void SetSeeFrustrumCulling(bool _boolean) noexcept { seeFrustrumCulling = _boolean; }

    // Gestion des caméras
    void HandleChangementCamera();
    void HandleContactsCamera();
    void HandleDeplacementFreeCamera(const float TempsEcoule);
    void HandleRotationKeyboardFreeCamera(const float TempsEcoule);
    void HandleRotationMouseFreeCamera();

    // Initialisation des caméras
    void Init();
    void HandleCameras(float tempsEcoule);
    void ResetToThirdPersonCamera();
    void UpdateSize();
	void UpdateSize(int width, int height);

	void Cleanup() noexcept {
	}

    void ExtractFrustumPlanes(XMMATRIX viewProjMatrix);
    bool IsObjectInFrustrum(BoundingBox* boundingBox) noexcept;
};
