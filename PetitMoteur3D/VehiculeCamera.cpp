#include "stdafx.h"
#include "VehiculeCamera.h"

VehiculeCamera::VehiculeCamera(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidDynamic* _vehicule) {
	Init(up_in, largeur, hauteur, camType, _vehicule);
}

void VehiculeCamera::Init(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidDynamic* _vehicule) {
	if (_vehicule != nullptr) {
		vehicule = _vehicule;

		PxVec3 pxVecPos;
		PxVec3 pxVecDir;

		GetPosDirCamera(&pxVecPos, &pxVecDir, camType);

		const XMVECTOR xmVecPosVehicule = XMVectorSet(pxVecPos.x, pxVecPos.y, pxVecPos.z, 1.0f);
		const XMVECTOR xmVecDirVehicule = XMVectorSet(pxVecDir.x, pxVecDir.y, pxVecDir.z, 0.0f);

		position = xmVecPosVehicule;
		direction = XMVector3Normalize(xmVecDirVehicule);
		up = XMVector3Normalize(up_in);

		pMatView = XMMatrixLookAtLH(xmVecPosVehicule, xmVecPosVehicule + xmVecDirVehicule, up_in);
		ChangeSize(largeur, hauteur, camType);
	}
}

void VehiculeCamera::Update(ECameraType camType) {
	if (vehicule != nullptr) {

		PxVec3 pxVecPos;
		PxVec3 pxVecDir;

		GetPosDirCamera(&pxVecPos, &pxVecDir, camType);

		const XMVECTOR xmVecPosVehicule = XMVectorSet(-pxVecPos.x, pxVecPos.y, pxVecPos.z, 1.0f);
		const XMVECTOR xmVecDirVehicule = XMVectorSet(pxVecDir.x, pxVecDir.y, pxVecDir.z, 0.0f);

		position = xmVecPosVehicule;
		direction = XMVector3Normalize(xmVecDirVehicule);

		pMatView = XMMatrixLookAtLH(position, position + direction, up);
		pMatViewProj = (pMatView) * (pMatProj);
	}
}

void VehiculeCamera::GetPosDirCamera(PxVec3* pxVecPos, PxVec3* pxVecDir, ECameraType camType) {
	switch (camType) {
		case FIRST_PERSON:
			*pxVecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_FIRST, Z_DIFF_FIRST));
			*pxVecDir = vehicule->getGlobalPose().q.rotate(PxVec3(0, 0, 1)) + PxVec3(0.0f, ORIENTATION_FIRST, 0.0f);

			break;
		case THIRD_PERSON:
			*pxVecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_THIRD, Z_DIFF_THIRD));
			*pxVecDir = vehicule->getGlobalPose().q.rotate(PxVec3(0, 0, 1)) + PxVec3(0.0f, ORIENTATION_THIRD, 0.0f);
			break;
		case BACK:
			*pxVecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_BACK, Z_DIFF_BACK));
			*pxVecDir = vehicule->getGlobalPose().q.rotate(PxVec3(0, 0, 1)) + PxVec3(0.0f, ORIENTATION_BACK, 0.0f);
			*pxVecDir = -*pxVecDir;
			break;
		default:
			break;
	}
}