#include "stdafx.h"
#include "VehiculeCamera.h"
#include "CameraManager.h"
#include "VehicleManager.h"
#include "GameObject/TypeObject.h"

#include "util.h"

#include <fstream>

void VehiculeCamera::Init(float largeur, float hauteur, ECameraType _camType, PxRigidBody* _vehicule) {
	if (_vehicule != nullptr) {
		vehicule = _vehicule;
		camType = _camType;

		Update();
		UpdateSize(largeur, hauteur);
	}
}

void VehiculeCamera::Update() {
	if (vehicule != nullptr) {
		PxTransform transformCamera;

		const float AngularVeloM = vehicule->getAngularVelocity().magnitude();
		if (AngularVeloM >= 2.2f && !isBrusque) {
			isBrusque = true;
		}
		else if (AngularVeloM < 0.1f && isBrusque){
			isBrusque = false;
		}

		if (isBrusque && camType != LEVEL) {
			transformCamera = GetTransformCameraBrusque();
			/*transformCamera = GetTransformCamera(vehicule, camType);
			transformCamera = GetTransformCameraSmooth(transformCamera);*/

		}
		else {
			transformCamera = GetTransformCamera(vehicule, camType);
		}

		if (isContact && !isBrusque) {
			position		= PxVec3ToXMVECTOR( updatedPosition );
			direction		= PxVec3ToXMVECTOR( (PXtoDX(vehicule->getGlobalPose().p) - updatedPosition).getNormalized() );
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

PxTransform VehiculeCamera::GetTransformCameraBrusque() {
	// Position
	PxVec3 cameraPosition = PXtoDX(XMVECTORToPxVec3(position));
	const PxVec3 vehiclePosition = vehicule->getGlobalPose().p;
	PxVec3 upVector = cameraPosition;

	PxVec3 diffDep = (vehiclePosition - cameraPosition) - (vehiclePosition - cameraPosition).getNormalized() * 36;
	cameraPosition += diffDep * 0.1f;

	PxVec3 diffUp = upVector.getNormalized()*(RADIUS_PLANET + 15) - upVector;
	cameraPosition += diffUp * 0.1f;

	// Orientation
	const PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();
	PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
	if (rightVector.isZero()) rightVector = vehicule->getGlobalPose().q.getBasisVector0();
	const PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

	const PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);

	return PxTransform(cameraPosition, PxQuat(rotationMatrix));
}

PxTransform VehiculeCamera::GetTransformCameraSmooth(PxTransform transformCamera)
{
	// Position
	PxVec3 cameraPosition = PXtoDX(XMVECTORToPxVec3(position));
	const PxVec3 posGoal = transformCamera.p;
	const PxVec3 vehiclePosition = vehicule->getGlobalPose().p;
	const PxVec3 upVector = posGoal;

	cameraPosition += (posGoal - cameraPosition) * 0.2f;

	// Orientation
	const PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();
	PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
	if (rightVector.isZero()) rightVector = vehicule->getGlobalPose().q.getBasisVector0();
	const PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

	const PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);

	return PxTransform(cameraPosition, PxQuat(rotationMatrix));

	return PxTransform();
}
