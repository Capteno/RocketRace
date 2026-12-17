#include "stdafx.h"
#include "Camera/VehicleCamera.h"

#include "Camera/CameraType.h"
#include "Utils/Constants.h"
#include "Utils/Conversions.h"

#include <PxPhysicsAPI.h>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void VehicleCamera::Init(float width, float height, float newScreenHeight, CameraType type, PxRigidBody* vehicleBody) {
		if (vehicleBody != nullptr) {
			vehicle = vehicleBody;
			camType = type;
			screenHeight = newScreenHeight;
			position = ToDirectX(vehicle->getGlobalPose().p);

			Update();
			UpdateSize(width, height);
		}
	}

	void VehicleCamera::Update(bool isInstant) {
		if (vehicle != nullptr) {
			PxTransform transformCamera;

			// Détection de mouvement brusque (hystérésis entre ENTRY_ABRUPT et EXIT_ABRUPT)
			const float angularVeloM = vehicle->getAngularVelocity().magnitude();
			if (angularVeloM >= ENTRY_ABRUPT && !isAbrupt) {
				isAbrupt = true;
			}
			else if (angularVeloM < EXIT_ABRUPT && isAbrupt) {
				isAbrupt = false;
			}

			// Choix du déplacement de la caméra
			if (camType == CameraType::Level || camType == CameraType::FirstPerson || isInstant) {
				transformCamera = GetTransformCamera();
			}
			else if (isAbrupt) {
				transformCamera = GetTransformCameraAbrupt();
			}
			else {
				transformCamera = GetTransformCamera();
				transformCamera = GetTransformCameraSmooth(transformCamera);
			}

			// En contact, la caméra se place à la position corrigée et regarde le véhicule
			if (isContact) {
				position = ToDirectX(updatedPosition);
				direction = ToDirectX((vehicle->getGlobalPose().p - updatedPosition).getNormalized());
			}
			else {
				position = ToDirectX(transformCamera.p);
				direction = ToDirectX(transformCamera.q.getBasisVector2());
			}

			up = ToDirectX(transformCamera.q.getBasisVector1());

			Camera::Update();
		}
	}

	// ==================================================================================================================================================== //
	// ================================================================= TRANSFORMATIONS ================================================================== //
	// ==================================================================================================================================================== //

	PxTransform VehicleCamera::GetTransformCamera() {
		const PxTransform pose = vehicle->getGlobalPose();

		// ===== Repère de référence =====
		PxQuat frame = pose.q;
		if (referenceFrame == ReferenceFrame::VelocityFrame) {
			// Avant = vitesse projetée sur le plan du véhicule (axe du véhicule si la vitesse est trop faible)
			const PxVec3 b1 = pose.q.getBasisVector1();
			PxVec3 b2 = vehicle->getLinearVelocity().getNormalized();
			b2 = b2 - b2.dot(b1) * b1;
			if (b2.magnitude() < 0.1f) {
				b2 = pose.q.getBasisVector2();
			}
			b2 = b2.getNormalized();
			frame = PxQuat(PxMat33(b1.cross(b2).getNormalized(), b1, b2));
		}

		// ===== Position et orientation selon le type de caméra =====
		switch (camType) {
		case CameraType::ThirdPerson:
			return PxTransform(	pose.p + frame.rotate(PxVec3(X_DIFF_THIRD, Y_DIFF_THIRD, Z_DIFF_THIRD)),
								frame * PxQuat(ORIENTATION_THIRD, PxVec3(-1.0f, 0.0f, 0.0f)));

		case CameraType::Back:
			// Demi-tour autour de l'axe vertical du véhicule, puis inclinaison vers le bas
			return PxTransform(	pose.p + frame.rotate(PxVec3(0.0f, Y_DIFF_BACK, Z_DIFF_BACK)),
								frame * PxQuat(PxPi, PxVec3(0.0f, 1.0f, 0.0f)) * PxQuat(ORIENTATION_BACK, PxVec3(-1.0f, 0.0f, 0.0f)));

		case CameraType::Level:
		{
			// Au-dessus du véhicule, regard vers le centre de la planète
			const PxVec3 levelPosition = pose.p.getNormalized() * (RADIUS_PLANET + Y_DIFF_LEVEL);
			const PxVec3 dir = -levelPosition.getNormalized();
			const PxVec3 b2 = frame.getBasisVector2();
			const PxVec3 forward = (b2 - b2.dot(dir) * dir).getNormalized();
			const PxVec3 left = forward.cross(dir).getNormalized();
			return PxTransform(levelPosition, PxQuat(PxMat33(left, forward, dir)));
		}

		default:	// FirstPerson ; Free n'est jamais une caméra de véhicule
			return PxTransform(pose.p + frame.rotate(PxVec3(0.0f, Y_DIFF_FIRST, Z_DIFF_FIRST)), frame);
		}
	}

	PxTransform VehicleCamera::GetTransformCameraSmooth(PxTransform transformCamera) {
		// Position
		PxVec3 cameraPosition = ToPhysX(position);
		const PxVec3 posGoal = transformCamera.p;
		const PxVec3 vehicleCenter = vehicle->getGlobalPose().p;
		const PxVec3 vehiclePosition = vehicleCenter + vehicleCenter.getNormalized() * HEIGHT_FOCUS;	// point visé : HEIGHT_FOCUS au-dessus du véhicule
		const PxVec3 upVector = posGoal;

		// Attraction vers la position cible
		cameraPosition += (posGoal - cameraPosition) * camSpeed;

		// Orientation vers le véhicule
		const PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();
		PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
		if (rightVector.isZero()) {
			rightVector = vehicle->getGlobalPose().q.getBasisVector0();
		}
		const PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

		const PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);

		return PxTransform(cameraPosition, PxQuat(rotationMatrix));
	}

	// ==================================================================================================================================================== //
	// ===================================================================== RÉGLAGES ===================================================================== //
	// ==================================================================================================================================================== //

	void VehicleCamera::SetStart() {
		camSpeed = 0.025f;

		const PxTransform pose = vehicle->getGlobalPose();
		position = ToDirectX(pose.p.getNormalized() * (RADIUS_PLANET + 50.0) - pose.q.getBasisVector2());
		direction = ToDirectX(-pose.q.getBasisVector1() + pose.q.getBasisVector2());
		up = ToDirectX(pose.q.getBasisVector2());

		Camera::Update();
	}

	// ==================================================================================================================================================== //
	// ===================================================================== PRIVÉES ====================================================================== //
	// ==================================================================================================================================================== //

	PxTransform VehicleCamera::GetTransformCameraAbrupt() {
		// Position
		PxVec3 cameraPosition = ToPhysX(position);
		PxVec3 vehiclePosition = vehicle->getGlobalPose().p;
		PxVec3 upVector = cameraPosition;

		// Attraction vers le véhicule et vers l'altitude cible
		float diffDistance = (vehiclePosition - cameraPosition).magnitude() - 36;
		cameraPosition += diffDistance * (vehiclePosition - cameraPosition).getNormalized() * 0.1f;

		PxVec3 diffUp = upVector.getNormalized() * (vehiclePosition.magnitude() + 12) - upVector;
		cameraPosition += diffUp * 0.1f;

		// Orientation vers le véhicule
		const PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();
		PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
		if (rightVector.isZero()) {
			rightVector = vehicle->getGlobalPose().q.getBasisVector0();
		}
		const PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

		const PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);

		return PxTransform(cameraPosition, PxQuat(rotationMatrix));
	}
} // namespace RocketRace
