#pragma once

#include "Camera/Camera.h"
#include "Camera/CameraType.h"
#include "Camera/VehicleCamera.h"
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"
#include "Utils/Singleton.h"

#include <array>
#include <variant>
#include <vector>

namespace RocketRace
{
	// Point de vue forcé depuis ImGui (debug) : par défaut la caméra courante
	struct CurrentView {};
	struct MiniMapView {};
	using DebugView = std::variant<CurrentView, CameraType, LightId, MiniMapView>;

	class CameraManager : public Singleton<CameraManager> {
	private:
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
		bool seeFrustumCulling = false;

		std::vector<DirectX::XMFLOAT4> planes;

		DebugView debugView;

	public:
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

		bool GetSeeFrustumCulling() const noexcept { return seeFrustumCulling; }
		void SetSeeFrustumCulling(bool _boolean) noexcept { seeFrustumCulling = _boolean; }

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

		void ExtractFrustumPlanes(DirectX::XMMATRIX viewProjMatrix);
		bool IsObjectInFrustum(const BoundingBox& boundingBox) noexcept;
	};
} // namespace RocketRace
