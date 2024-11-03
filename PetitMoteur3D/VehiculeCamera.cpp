#include "stdafx.h"
#include "VehiculeCamera.h"

VehiculeCamera::VehiculeCamera(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidDynamic* _vehicule) {
	Init(up_in, largeur, hauteur, camType, _vehicule);
}

void VehiculeCamera::Init(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidDynamic* _vehicule) {
	if (_vehicule != nullptr) {
		vehicule = _vehicule;

		float yDiffWithVehicule = 15.0f;
		float zDiffWithVehicule = -150.0f;

		if (camType == FIRST_PERSON) {
			yDiffWithVehicule = 0.0f;
			zDiffWithVehicule = 15.0f;
		}

		//PxVec3 newPos = vehicule->getGlobalPose().p + PxVec3(0.0f, yDiffWithVehicule, zDiffWithVehicule);
		PxVec3 newPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, yDiffWithVehicule, zDiffWithVehicule));
		XMVECTOR positionVehicule = XMVectorSet(newPos.x, newPos.y, newPos.z, 1.0f);
		PxVec3 forward = vehicule->getGlobalPose().q.rotate(PxVec3(0, 0, 1)) + PxVec3(0.0f, -0.1f, 0.0f);
		XMVECTOR directionVehicule = XMVectorSet(forward.x, forward.y, forward.z, 0.0f) ;

		position = positionVehicule;
		direction = XMVector3Normalize(directionVehicule);
		up = XMVector3Normalize(up_in);

		pMatView = XMMatrixLookAtLH(positionVehicule, positionVehicule + directionVehicule, up_in);
		//pMatViewProj = (pMatView) * (pMatProj);
		ChangeSize(largeur, hauteur, camType);
	}
}

void VehiculeCamera::Update(ECameraType camType) {
	float yDiffWithVehicule = 15.0f;
	float zDiffWithVehicule = -150.0f;

	if (camType == FIRST_PERSON) {
		yDiffWithVehicule = 0.0f;
		zDiffWithVehicule = 15.0f;
	}

	//PxVec3 newPos = vehicule->getGlobalPose().p + PxVec3(0.0f, yDiffWithVehicule, zDiffWithVehicule);
	PxVec3 newPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, yDiffWithVehicule, zDiffWithVehicule));
	XMVECTOR positionVehicule = XMVectorSet(newPos.x, newPos.y, newPos.z, 1.0f);
	PxVec3 forward = vehicule->getGlobalPose().q.rotate(PxVec3(0, 0, 1)) + PxVec3(0.0f, -0.1f, 0.0f);
	XMVECTOR directVehicule = XMVectorSet(forward.x, forward.y, forward.z, 0.0f);
	position = positionVehicule;
	direction = XMVector3Normalize(directVehicule);

	// Matrice de la vision
	pMatView = XMMatrixLookAtLH(position, position + direction, up);
	// Recalculer matViewProj
	pMatViewProj = (pMatView) * (pMatProj);
}