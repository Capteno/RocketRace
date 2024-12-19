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
		position = PxVec3ToXMVECTOR(PXtoDX(vehicule->getGlobalPose().p));

		Update();
		UpdateSize(largeur, hauteur);
	}
}

void VehiculeCamera::Update(bool instant) {
	if (vehicule != nullptr) {
		PxTransform transformCamera;

		// Détection de mouvement brusque
		const float AngularVeloM = vehicule->getAngularVelocity().magnitude();
		if (AngularVeloM >= ENTRY_BRUSQUE && !isBrusque) {
			isBrusque = true;
		}
		else if (AngularVeloM < EXIT_BRUSQUE && isBrusque){
			isBrusque = false;
		}

		// Choix du déplacement de la caméra
		if (camType == LEVEL || camType == FIRST_PERSON || instant) {
			transformCamera = GetTransformCamera();
		}
		else if (isBrusque) {
			transformCamera = GetTransformCameraBrusque();
		}
		else {
			transformCamera = GetTransformCamera();
			transformCamera = GetTransformCameraSmooth(transformCamera);
		}

		// Mise à jour du déplacement en cas de contact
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

PxTransform VehiculeCamera::GetTransformCamera()
{
	const PxVec3 b0 = vehicule->getGlobalPose().q.getBasisVector0();
	const PxVec3 b1 = vehicule->getGlobalPose().q.getBasisVector1();
	const PxVec3 b2 = vehicule->getGlobalPose().q.getBasisVector2();

	PxMat33 mat;
	PxQuat rotationX;
	PxVec3 vecPos;

	if (vehicule != nullptr) {
		switch (camType) {
		case FIRST_PERSON:
			vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_FIRST, Z_DIFF_FIRST));
			mat = PxMat33(b0, b1, b2);
			break;

		case THIRD_PERSON:
			vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(X_DIFF_THIRD, Y_DIFF_THIRD, Z_DIFF_THIRD));
			mat = PxMat33(b0, b1, b2);
			rotationX = PxQuat(ORIENTATION_THIRD, PxVec3(-1.0f, 0.0f, 0.0f));
			mat = mat * PxMat33(rotationX);
			break;

		case BACK:
			vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_BACK, Z_DIFF_BACK));
			mat = PxMat33(-b0, b1, -b2);
			rotationX = PxQuat(ORIENTATION_BACK, PxVec3(-1.0f, 0.0f, 0.0f));
			mat = mat * PxMat33(rotationX);
			break;
		case LEVEL:
		{
			vecPos = vehicule->getGlobalPose().p.getNormalized() * (RADIUS_PLANET + Y_DIFF_LEVEL);
			const PxVec3 dir = -vecPos.getNormalized();
			const PxVec3 b2bis = (b2 - b2.dot(dir) * dir).getNormalized();
			const PxVec3 gauche = b2bis.cross(dir).getNormalized();
			mat = PxMat33(gauche, b2bis, dir);
			break;
		}
		default:
			break;
		}
	}
	return PxTransform(vecPos, PxQuat(mat));
}

PxTransform VehiculeCamera::GetTransformCameraBis()
{
	PxVec3 b1 = vehicule->getGlobalPose().q.getBasisVector1();
	PxVec3 b2 = vehicule->getLinearVelocity().getNormalized();
	PxVec3 b2bis = vehicule->getGlobalPose().q.getBasisVector2();
	b2 = b2 - b2.dot(b1) * b1;
	b2 = b2.getNormalized();
	if (b2.magnitude() < 0.1f) b2 = b2bis;
	PxVec3 b0 = b1.cross(b2).getNormalized();

	PxQuat newQuat = PxQuat(PxMat33(b0, b1, b2));

	PxMat33 mat;
	PxQuat rotationX;
	PxVec3 vecPos;

	if (vehicule != nullptr) {
		switch (camType) {
		case FIRST_PERSON:
			vecPos = vehicule->getGlobalPose().p + newQuat.rotate(PxVec3(0.0f, Y_DIFF_FIRST, Z_DIFF_FIRST));
			mat = PxMat33(b0, b1, b2);
			break;

		case THIRD_PERSON:
			vecPos = vehicule->getGlobalPose().p + newQuat.rotate(PxVec3(X_DIFF_THIRD, Y_DIFF_THIRD, Z_DIFF_THIRD));
			mat = PxMat33(b0, b1, b2);
			rotationX = PxQuat(ORIENTATION_THIRD, PxVec3(-1.0f, 0.0f, 0.0f));
			mat = mat * PxMat33(rotationX);
			break;

		case BACK:
			vecPos = vehicule->getGlobalPose().p + newQuat.rotate(PxVec3(0.0f, Y_DIFF_BACK, Z_DIFF_BACK));
			mat = PxMat33(-b0, b1, -b2);
			rotationX = PxQuat(ORIENTATION_BACK, PxVec3(-1.0f, 0.0f, 0.0f));
			mat = mat * PxMat33(rotationX);
			break;
		case LEVEL:
		{
			vecPos = vehicule->getGlobalPose().p.getNormalized() * (RADIUS_PLANET + Y_DIFF_LEVEL);
			const PxVec3 dir = -vecPos.getNormalized();
			const PxVec3 b2bis = (b2 - b2.dot(dir) * dir).getNormalized();
			const PxVec3 gauche = b2bis.cross(dir).getNormalized();
			mat = PxMat33(gauche, b2bis, dir);
			break;
		}
		default:
			break;
		}
	}
	return PxTransform(vecPos, PxQuat(mat));
}

PxTransform VehiculeCamera::GetTransformCameraBrusque() {
	// Position
	PxVec3 cameraPosition = PXtoDX(XMVECTORToPxVec3(position));
	PxVec3 vehiclePosition = vehicule->getGlobalPose().p;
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
	PxVec3 vehiclePosition = vehicule->getGlobalPose().p;
	vehiclePosition = vehiclePosition.getNormalized() * (vehiclePosition.magnitude() + HEIGHT_FOCUS);
	const PxVec3 upVector = posGoal;
	
	// Attraction
	cameraPosition += (posGoal - cameraPosition) * 0.2f;

	// Orientation
	const PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();
	PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
	if (rightVector.isZero()) rightVector = vehicule->getGlobalPose().q.getBasisVector0();
	const PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

	const PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);

	return PxTransform(cameraPosition, PxQuat(rotationMatrix));
}
