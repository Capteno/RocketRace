#pragma once

#include "Camera/Camera.h"
#include "Camera/CameraType.h"
#include "Camera/VehicleCamera.h"
#include "Light/LightId.h"
#include "MeshObject/Drawable.h"
#include "Render/Frustum.h"
#include "Utils/Singleton.h"

#include <array>
#include <variant>

namespace RocketRace
{
	// Point de vue forcé depuis ImGui (debug) : par défaut la caméra courante
	struct CurrentView {};
	struct MiniMapView {};
	using DebugView = std::variant<CurrentView, CameraType, LightId, MiniMapView>;

	class CameraManager : public Singleton<CameraManager> {
	private:
		// Taille de la fenêtre
		float width = 1920;
		float height = 1080;
		float screenHeight = 1080;	// référence de l'angle de vue : 45° quand la fenêtre a la hauteur de l'écran

		Camera        freeCamera;        // caméra libre de debug
		VehicleCamera levelCamera;       // vue de dessus
		VehicleCamera firstPersonCamera; // première personne
		VehicleCamera thirdPersonCamera; // troisième personne
		VehicleCamera backCamera;        // regarde derrière le véhicule

		// Accès par CameraType ; même ordre que l'enum
		std::array<Camera*, cameraTypeCount> cameras{ &freeCamera, &levelCamera, &firstPersonCamera, &thirdPersonCamera, &backCamera };

		// Caméra courante et précédente (retour après la caméra arrière)
		CameraType     currentTypeCamera = CameraType::ThirdPerson;
		CameraType     lastCameraType = CameraType::ThirdPerson;
		Camera*        currentCamera = &thirdPersonCamera;
		VehicleCamera* currentVehicleCamera = &thirdPersonCamera;
		Camera*        lastCamera = &thirdPersonCamera;

		bool isVKeyPreviouslyPressed = false;
		bool isFrustumCullingVisible = false;

		Frustum frustum;

		DebugView debugView;

		// Changement de caméra et collisions
		void HandleCameraChange();
		void HandleContactsCamera();

		// Contrôle de la caméra libre
		void HandleMovementFreeCamera(const float elapsedTime);
		void HandleRotationKeyboardFreeCamera(const float elapsedTime);
		void HandleRotationMouseFreeCamera();

		void UpdateSize();

	public:
		// ===== Cycle de vie =====
		void Init();
		void BindVehicle();	// à rappeler chaque fois que l'acteur PhysX du véhicule est recréé (Restart)
		void HandleCameras(float elapsedTime);
		void ResetToThirdPersonCamera();
		void UpdateSize(int width, int height);

		// ===== Accesseurs =====
		Camera&        GetFreeCamera() noexcept { return freeCamera; }
		VehicleCamera& GetLevelCamera() noexcept { return levelCamera; }
		CameraType     GetCurrentCameraType() noexcept { return currentTypeCamera; }
		Camera&        GetCamera(CameraType cameraType) noexcept { return *cameras[ToIndex(cameraType)]; }
		Camera*        GetCurrentCamera() noexcept { return currentCamera; }
		VehicleCamera* GetCurrentVehicleCamera() noexcept { return currentVehicleCamera; }

		DirectX::XMMATRIX GetCurrentMatViewProj();

		void SetDebugView(DebugView view) noexcept { debugView = view; }

		float GetWidth() const noexcept { return width; }
		float GetHeight() const noexcept { return height; }

		// ===== Frustum culling =====
		bool IsFrustumCullingVisible() const noexcept { return isFrustumCullingVisible; }
		void SetFrustumCullingVisible(bool value) noexcept { isFrustumCullingVisible = value; }

		bool IsObjectInFrustum(const BoundingBox& boundingBox) const noexcept { return frustum.Intersects(boundingBox); }
	};
} // namespace RocketRace
