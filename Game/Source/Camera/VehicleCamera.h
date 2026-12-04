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
		physx::PxRigidBody* vehicle = nullptr;

		enum ReferenceFrame {
			VehicleFrame,
			VelocityFrame,
		};

		bool isContact = false;
		physx::PxVec3 updatedPosition = { 0.0f, 0.0f, 0.0f };

		bool isAbrupt = false;

		ReferenceFrame referenceFrame = VehicleFrame;

		float camSpeed = 0.15f;

	public:
		VehicleCamera() = default;

		~VehicleCamera() { vehicle = nullptr; }

		void Init(float width, float height, ECameraType camType, physx::PxRigidBody* _vehicle);

		void Update(bool instant = false);

		physx::PxTransform GetTransformCamera();

		physx::PxTransform GetTransformCameraAbrupt();
		physx::PxTransform GetTransformCameraSmooth(physx::PxTransform transformCamera);

		void SetIsContact(bool value) noexcept { isContact = value; }
		void SetUpdatedPosition(physx::PxVec3 value) { updatedPosition = value; }
		void SetStart();

		void SetCamSpeed(float value) noexcept { camSpeed = value; }
	};
} // namespace RocketRace
