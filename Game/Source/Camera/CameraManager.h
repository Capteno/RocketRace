#pragma once

#include "Camera/Camera.h"
#include "Camera/CameraType.h"
#include "Camera/SelectedView.h"
#include "Camera/VehicleCamera.h"
#include "MeshObject/Object3D.h"

#include <vector>

namespace RocketRace
{
	class CameraManager {
	private:
		CameraManager() = default;
		~CameraManager() = default;

		CameraManager(const CameraManager&) = delete;
		CameraManager& operator=(const CameraManager&) = delete;

		float 		   width = 1920;
		float 		   height = 1080;

		Camera          freeCamera;        // Camera de debug
		VehicleCamera  levelCamera;       // Caméra vue de dessus
		VehicleCamera  firstPersonCamera; // First Person Camera
		VehicleCamera  thirdPersonCamera; // Third Person Camera
		VehicleCamera  backCamera;        // Camera regardant derrière le véhicule

		ECameraType     currentTypeCamera = THIRD_PERSON;
		ECameraType     lastCamera = THIRD_PERSON;
		Camera*         pCurrentCamera          = &thirdPersonCamera;
		VehicleCamera* pCurrentVehicleCamera  = &thirdPersonCamera;
		Camera*         pLastCamera             = &thirdPersonCamera;

		bool isVKeyPreviouslyPressed = false;
		bool seeFrustrumCulling = false;

		std::vector<DirectX::XMFLOAT4> planes;

		SSelectedView::Enum SelectedView = SSelectedView::CURRENT_VIEW;

	public:
		static CameraManager& GetInstance() {
			static CameraManager instance;
			return instance;
		}

		// Méthodes d'accès aux caméras
		Camera&         GetFreeCamera() noexcept             { return freeCamera; }
		VehicleCamera& GetLevelCamera() noexcept            { return levelCamera; }
		VehicleCamera& GetFirstPersonCamera() noexcept      { return firstPersonCamera; }
		VehicleCamera& GetThirdPersonCamera() noexcept      { return thirdPersonCamera; }
		VehicleCamera& GetBackCamera() noexcept             { return backCamera; }
		ECameraType     GetCurrentCameraType() noexcept      { return currentTypeCamera; }
		Camera*         GetCurrentCamera() noexcept          { return pCurrentCamera; }
		VehicleCamera* GetCurrentVehicleCamera() noexcept  { return pCurrentVehicleCamera; }

		DirectX::XMMATRIX GetCurrentMatViewProj();

		void SetSelectedView(SSelectedView::Enum view) noexcept { SelectedView = view; }

		float GetWidth() const noexcept { return width; }
		float GetHeight() const noexcept { return height; }

		bool GetSeeFrustrumCulling() const noexcept { return seeFrustrumCulling; }
		void SetSeeFrustrumCulling(bool _boolean) noexcept { seeFrustrumCulling = _boolean; }

		// Gestion des caméras
		void HandleCameraChange();
		void HandleContactsCamera();
		void HandleMovementFreeCamera(const float ElapsedTime);
		void HandleRotationKeyboardFreeCamera(const float ElapsedTime);
		void HandleRotationMouseFreeCamera();

		// Initialisation des caméras
		void Init();
		void HandleCameras(float elapsedTime);
		void ResetToThirdPersonCamera();
		void UpdateSize();
		void UpdateSize(int width, int height);

		void Cleanup() noexcept {
		}

		void ExtractFrustumPlanes(DirectX::XMMATRIX viewProjMatrix);
		bool IsObjectInFrustrum(BoundingBox* boundingBox) noexcept;
	};
} // namespace RocketRace
