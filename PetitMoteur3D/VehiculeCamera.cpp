#include "stdafx.h"
#include "VehiculeCamera.h"
#include "CameraManager.h"
#include "TypeObject.h"

VehiculeCamera::VehiculeCamera(float largeur, float hauteur, ECameraType camType, PxRigidBody* _vehicule) {
	if (_vehicule != nullptr) { Init(largeur, hauteur, camType, _vehicule); }
}

void VehiculeCamera::Init(float largeur, float hauteur, ECameraType _camType, PxRigidBody* _vehicule) {
	if (_vehicule != nullptr) {
		vehicule = _vehicule;
		camType = _camType;

		InitPhysXCamera();

		Update();

		ChangeSize(largeur, hauteur);
	}
}

void VehiculeCamera::InitPhysXCamera() {
	if (vehicule != nullptr) {

		PxTransform transformCamera = GetTransformCamera();
		
		rigidDynamic = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(transformCamera);
		if (rigidDynamic) {
			PxShape* pShapeCamera = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(X_PHYSX_CAMERA, Y_PHYSX_CAMERA, Z_PHYSX_CAMERA)), *PhysXManager::GetInstance().GetMaterial());
			if (pShapeCamera) {
				PxFilterData cameraFilterData;
				cameraFilterData.word0 = STypeObject::eCamera;
				pShapeCamera->setSimulationFilterData(cameraFilterData);
				rigidDynamic->attachShape(*pShapeCamera);
				pShapeCamera->release();
			}
			if (camType == CameraManager::GetInstance().GetCurrentCameraType())
				PhysXManager::GetInstance().GetScene()->addActor(*rigidDynamic);
		}
	}
}

void VehiculeCamera::Update() {
	if (vehicule != nullptr) {

		const PxTransform transformCamera = GetTransformCamera();

		rigidDynamic->setGlobalPose(transformCamera);

		position = XMVectorSet(-rigidDynamic->getGlobalPose().p.x, rigidDynamic->getGlobalPose().p.y, rigidDynamic->getGlobalPose().p.z, 1.0f);
		up = XMVectorSet(-rigidDynamic->getGlobalPose().q.getBasisVector1().x, rigidDynamic->getGlobalPose().q.getBasisVector1().y, rigidDynamic->getGlobalPose().q.getBasisVector1().z, 1.0f);
		direction = XMVectorSet(-rigidDynamic->getGlobalPose().q.getBasisVector2().x, rigidDynamic->getGlobalPose().q.getBasisVector2().y, rigidDynamic->getGlobalPose().q.getBasisVector2().z, 1.0f);
		
		/*if		(CameraManager::GetInstance().GetCurrentCameraType() == FIRST_PERSON)	{ xmVecDirVehicule += XMVectorSet(0.0f, ORIENTATION_FIRST, 0.0f, 0.0f); }
		else if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON)	{ xmVecDirVehicule += XMVectorSet(0.0f, ORIENTATION_THIRD, 0.0f, 0.0f); }
		else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK)			{ xmVecDirVehicule += XMVectorSet(0.0f, ORIENTATION_BACK, 0.0f, 0.0f); }
		else if (CameraManager::GetInstance().GetCurrentCameraType() == LEVEL)			{ xmVecDirVehicule += XMVectorSet(0.0f, ORIENTATION_LEVEL, 0.0f, 0.0f); }*/

		pMatView = XMMatrixLookAtLH(position, position + direction, up);
		pMatViewProj = (pMatView) * (pMatProj);
	}
}

PxTransform VehiculeCamera::GetTransformCamera() {
	PxVec3 b0 = vehicule->getGlobalPose().q.getBasisVector0();
	PxVec3 b1 = vehicule->getGlobalPose().q.getBasisVector1();
	PxVec3 b2 = vehicule->getGlobalPose().q.getBasisVector2();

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
			vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_THIRD, Z_DIFF_THIRD));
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
			vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_LEVEL, Z_DIFF_LEVEL));
			mat = PxMat33(b0, b2, -b1);
			break;

		default:
			break;
		}
		
		return PxTransform(vecPos, PxQuat(mat));
	}
}