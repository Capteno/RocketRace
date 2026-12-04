#include "stdafx.h"
#include "Camera/VehicleCamera.h"

#include "Camera/CameraType.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	void VehicleCamera::Init(float width, float height, CameraType _camType, PxRigidBody* _vehicle) {
		if (_vehicle != nullptr) {
			vehicle = _vehicle;
			camType = _camType;
			position = PxVec3ToXMVECTOR(PXtoDX(vehicle->getGlobalPose().p));

			Update();
			UpdateSize(width, height);
		}
	}

	void VehicleCamera::Update(bool instant) {
		if (vehicle != nullptr) {
			PxTransform transformCamera;

			// Détection de mouvement brusque
			const float AngularVeloM = vehicle->getAngularVelocity().magnitude();
			if (AngularVeloM >= ENTRY_ABRUPT && !isAbrupt) {
				isAbrupt = true;
			}
			else if (AngularVeloM < EXIT_ABRUPT && isAbrupt){
				isAbrupt = false;
			}

			// Choix du déplacement de la caméra
			if (camType == CameraType::Level || camType == CameraType::FirstPerson || instant) {
				transformCamera = GetTransformCamera();
			}
			else if (isAbrupt) {
				transformCamera = GetTransformCameraAbrupt();
			}
			else {
				transformCamera = GetTransformCamera();
				transformCamera = GetTransformCameraSmooth(transformCamera);
			}

			// Mise à jour du déplacement en cas de contact
			if (isContact) {
				position		= PxVec3ToXMVECTOR( updatedPosition );
				direction		= PxVec3ToXMVECTOR( (PXtoDX(vehicle->getGlobalPose().p) - updatedPosition).getNormalized() );
			}
			else {
				position		= PxVec3ToXMVECTOR( PXtoDX(transformCamera.p) );
				direction		= PxVec3ToXMVECTOR( PXtoDX(transformCamera.q.getBasisVector2()) );
			}

			up				= PxVec3ToXMVECTOR( PXtoDX(transformCamera.q.getBasisVector1()) );

			pMatView		= XMMatrixLookAtLH(position, position + direction, up);
			pMatViewProj	= (pMatView) * (pMatProj);
		}
	}

	PxTransform VehicleCamera::GetTransformCamera()
	{
		PxVec3 b0, b1, b2;
		PxQuat newQuat;

		if (referenceFrame == ReferenceFrame::VehicleFrame) {
			b0 = vehicle->getGlobalPose().q.getBasisVector0();
			b1 = vehicle->getGlobalPose().q.getBasisVector1();
			b2 = vehicle->getGlobalPose().q.getBasisVector2();

			newQuat = PxQuat(PxMat33(b0, b1, b2));
		}
		else {
			b1 = vehicle->getGlobalPose().q.getBasisVector1();
			b2 = vehicle->getLinearVelocity().getNormalized();
			PxVec3 b2alt = vehicle->getGlobalPose().q.getBasisVector2();
			b2 = b2 - b2.dot(b1) * b1;
			if (b2.magnitude() < 0.1f) b2 = b2alt;
			b2 = b2.getNormalized();
			b0 = b1.cross(b2).getNormalized();

			newQuat = PxQuat(PxMat33(b0, b1, b2));
		}

		PxMat33 mat;
		PxQuat rotationX;
		PxVec3 vecPos;

		if (vehicle != nullptr) {
			switch (camType) {
			case CameraType::FirstPerson:
				vecPos = vehicle->getGlobalPose().p + newQuat.rotate(PxVec3(0.0f, Y_DIFF_FIRST, Z_DIFF_FIRST));
				mat = PxMat33(b0, b1, b2);
				break;

			case CameraType::ThirdPerson:
				vecPos = vehicle->getGlobalPose().p + newQuat.rotate(PxVec3(X_DIFF_THIRD, Y_DIFF_THIRD, Z_DIFF_THIRD));
				mat = PxMat33(b0, b1, b2);
				rotationX = PxQuat(ORIENTATION_THIRD, PxVec3(-1.0f, 0.0f, 0.0f));
				mat = mat * PxMat33(rotationX);
				break;

			case CameraType::Back:
				vecPos = vehicle->getGlobalPose().p + newQuat.rotate(PxVec3(0.0f, Y_DIFF_BACK, Z_DIFF_BACK));
				mat = PxMat33(-b0, b1, -b2);
				rotationX = PxQuat(ORIENTATION_BACK, PxVec3(-1.0f, 0.0f, 0.0f));
				mat = mat * PxMat33(rotationX);
				break;
			case CameraType::Level:
			{
				vecPos = vehicle->getGlobalPose().p.getNormalized() * (RADIUS_PLANET + Y_DIFF_LEVEL);
				const PxVec3 dir = -vecPos.getNormalized();
				const PxVec3 b2alt = (b2 - b2.dot(dir) * dir).getNormalized();
				const PxVec3 left = b2alt.cross(dir).getNormalized();
				mat = PxMat33(left, b2alt, dir);
				break;
			}
			default:
				break;
			}
		}
		return PxTransform(vecPos, PxQuat(mat));
	}

	PxTransform VehicleCamera::GetTransformCameraAbrupt() {
		// Position
		PxVec3 cameraPosition = PXtoDX(XMVECTORToPxVec3(position));
		PxVec3 vehiclePosition = vehicle->getGlobalPose().p;
		PxVec3 upVector = cameraPosition;

		// Attraction
		float diffDistance = (vehiclePosition - cameraPosition).magnitude() - 36;
		if (false && diffDistance < 0) diffDistance = 0;
		cameraPosition += diffDistance * (vehiclePosition - cameraPosition).getNormalized() * 0.1f;

		PxVec3 diffUp = upVector.getNormalized()*(vehiclePosition.magnitude() + 12) - upVector;
		cameraPosition += diffUp * 0.1f;

		// Orientation
		const PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();
		PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
		if (rightVector.isZero()) rightVector = vehicle->getGlobalPose().q.getBasisVector0();
		const PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

		const PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);

		return PxTransform(cameraPosition, PxQuat(rotationMatrix));
	}

	PxTransform VehicleCamera::GetTransformCameraSmooth(PxTransform transformCamera)
	{
		// Position
		PxVec3 cameraPosition = PXtoDX(XMVECTORToPxVec3(position));
		const PxVec3 posGoal = transformCamera.p;
		PxVec3 vehiclePosition = vehicle->getGlobalPose().p;
		vehiclePosition = vehiclePosition.getNormalized() * (vehiclePosition.magnitude() + HEIGHT_FOCUS);
		const PxVec3 upVector = posGoal;

		// Attraction
		cameraPosition += (posGoal - cameraPosition) * camSpeed;

		// Orientation
		const PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();
		PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
		if (rightVector.isZero()) rightVector = vehicle->getGlobalPose().q.getBasisVector0();
		const PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

		const PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);

		return PxTransform(cameraPosition, PxQuat(rotationMatrix));
	}

	void VehicleCamera::SetStart()
	{
		camSpeed = 0.025f;

		position	= PxVec3ToXMVECTOR(PXtoDX(vehicle->getGlobalPose().p.getNormalized() * (RADIUS_PLANET + 50.0) - vehicle->getGlobalPose().q.getBasisVector2()));
		direction	= PxVec3ToXMVECTOR(PXtoDX(-vehicle->getGlobalPose().q.getBasisVector1() + vehicle->getGlobalPose().q.getBasisVector2()));
		up			= PxVec3ToXMVECTOR(PXtoDX(vehicle->getGlobalPose().q.getBasisVector2()));

		pMatView = XMMatrixLookAtLH(position, position + direction, up);
		pMatViewProj = (pMatView) * (pMatProj);
	}
} // namespace RocketRace
