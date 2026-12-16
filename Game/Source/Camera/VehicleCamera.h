#pragma once

#include "Camera/Camera.h"
#include "Camera/CameraType.h"
#include "PhysX/PhysXManager.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class VehicleCamera : public Camera
	{
	private:
		enum class ReferenceFrame {
			VehicleFrame,
			VelocityFrame,
		};

		physx::PxRigidBody* vehicle = nullptr;

		// Contact avec le décor
		bool isContact = false;
		physx::PxVec3 updatedPosition = { 0.0f, 0.0f, 0.0f };	// position après contact, repère PhysX

		// Mouvement
		bool isAbrupt = false;
		ReferenceFrame referenceFrame = ReferenceFrame::VehicleFrame;
		float camSpeed = 0.15f;

		physx::PxTransform GetTransformCameraAbrupt();

	public:
		// ===== Cycle de vie =====
		VehicleCamera() = default;
		~VehicleCamera() { vehicle = nullptr; }

		void Init(float width, float height, float newScreenHeight, CameraType camType, physx::PxRigidBody* vehicleBody);
		void Update(bool isInstant = false);

		// ===== Transformations =====
		physx::PxTransform GetTransformCamera();
		physx::PxTransform GetTransformCameraSmooth(physx::PxTransform transformCamera);

		// ===== Réglages =====
		void SetContact(bool value) noexcept { isContact = value; }
		void SetUpdatedPosition(physx::PxVec3 value) { updatedPosition = value; }
		void SetStart();
		void SetCamSpeed(float value) noexcept { camSpeed = value; }
	};
} // namespace RocketRace
