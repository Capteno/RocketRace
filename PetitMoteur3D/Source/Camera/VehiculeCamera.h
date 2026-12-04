#pragma once

#include "Camera/Camera.h"
#include "Camera/CameraType.h"
#include "PhysX/PhysXManager.h"

#include <PxPhysicsAPI.h>

namespace PM3D
{
	class VehiculeCamera : public Camera
	{
	private:
		physx::PxRigidBody* vehicule = nullptr;

		enum Repere {
			Vehicule,
			Vitesse,
		};

		bool isContact = false;
		physx::PxVec3 updatedPosition = { 0.0f, 0.0f, 0.0f };

		bool isBrusque = false;

		Repere repere = Vehicule;

		float camSpeed = 0.15f;

	public:
		VehiculeCamera() = default;

		~VehiculeCamera() { vehicule = nullptr; }

		void Init(float largeur, float hauteur, ECameraType camType, physx::PxRigidBody* _vehicule);

		void Update(bool instant = false);

		physx::PxTransform GetTransformCamera();

		physx::PxTransform GetTransformCameraBrusque();
		physx::PxTransform GetTransformCameraSmooth(physx::PxTransform transformCamera);

		void SetIsContact(bool value) noexcept { isContact = value; }
		void SetUpdatedPosition(physx::PxVec3 value) { updatedPosition = value; }
		void SetStart();

		void SetCamSpeed(float value) noexcept { camSpeed = value; }
	};
} // namespace PM3D
