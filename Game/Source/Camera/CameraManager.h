#pragma once

#include "Camera/Camera.h"
#include "Camera/CameraType.h"
#include "Camera/VehicleCamera.h"
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"

#include <array>
#include <variant>
#include <vector>

namespace RocketRace
{
	// Point de vue forcé depuis ImGui (debug) : par défaut la caméra courante
	struct CurrentView {};
	struct MiniMapView {};
	using DebugView = std::variant<CurrentView, CameraType, LightId, MiniMapView>;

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

		// Accès par CameraType ; même ordre que l'enum
		std::array<Camera*, cameraTypeCount> cameras{ &freeCamera, &levelCamera, &firstPersonCamera, &thirdPersonCamera, &backCamera };

		CameraType      currentTypeCamera = CameraType::ThirdPerson;
		CameraType      lastCamera = CameraType::ThirdPerson;
		Camera*         pCurrentCamera          = &thirdPersonCamera;
		VehicleCamera* pCurrentVehicleCamera  = &thirdPersonCamera;
		Camera*         pLastCamera             = &thirdPersonCamera;

		bool isVKeyPreviouslyPressed = false;
		bool seeFrustrumCulling = false;

		std::vector<DirectX::XMFLOAT4> planes;

		DebugView debugView;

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
		CameraType      GetCurrentCameraType() noexcept      { return currentTypeCamera; }
		Camera&         GetCamera(CameraType cameraType) noexcept { return *cameras[ToIndex(cameraType)]; }
		Camera*         GetCurrentCamera() noexcept          { return pCurrentCamera; }
		VehicleCamera* GetCurrentVehicleCamera() noexcept  { return pCurrentVehicleCamera; }

		DirectX::XMMATRIX GetCurrentMatViewProj();

		void SetDebugView(DebugView view) noexcept { debugView = view; }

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
