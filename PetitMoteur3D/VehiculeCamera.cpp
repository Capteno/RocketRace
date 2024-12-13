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
		if (AngularVeloM < 2.2f || camType == LEVEL) {
			transformCamera = GetTransformCamera(vehicule, camType);
		}
		else {
			transformCamera = GetTransformCameraBrusque();
		}

		if (isContact) {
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
	if (!vehicule) {
		return PxTransform(PxVec3(0, 0, 0), PxQuat(PxIdentity));
	}

	PxVec3 cameraPosition = PXtoDX(XMVECTORToPxVec3(position));
	const PxVec3 vehiclePosition = vehicule->getGlobalPose().p;
	const PxVec3 upVector = cameraPosition.getNormalized();

	if ((vehiclePosition - cameraPosition).normalize() > 36.0f) {
		cameraPosition += (vehiclePosition - cameraPosition) * 0.00001f;
		cameraPosition += upVector * 0.0001f;
	}

	const PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();
	const PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
	const PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

	const PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);

	return PxTransform(cameraPosition, PxQuat(rotationMatrix));
}
