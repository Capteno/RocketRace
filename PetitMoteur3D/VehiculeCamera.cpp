#include "stdafx.h"
#include "VehiculeCamera.h"
#include "CameraManager.h"
#include "TypeObject.h"

VehiculeCamera::VehiculeCamera(float largeur, float hauteur, ECameraType camType, PxRigidBody* _vehicule) {
	if (_vehicule != nullptr) { Init(largeur, hauteur, camType, _vehicule); }
}

void VehiculeCamera::Init(float largeur, float hauteur, ECameraType camType, PxRigidBody* _vehicule) {
	if (_vehicule != nullptr) {
		vehicule = _vehicule;

		PxVec3 pxVecPos;
		PxVec3 pxVecDir;

		GetPosDirVehicule(&pxVecPos, &pxVecDir, camType);
		InitPhysXCamera(pxVecPos, pxVecDir, camType);
		
		Update(camType);
		ChangeSize(largeur, hauteur, camType);
	}
}

void VehiculeCamera::InitPhysXCamera(PxVec3 pxVecPos, PxVec3 pxVecDir, ECameraType camType) {
	if (vehicule != nullptr) {
		PxVec3 viewY = pxVecDir.cross(PxVec3(0, 1, 0));
		const PxMat33 m(pxVecDir.cross(viewY), viewY, -pxVecDir);
		PxTransform transformCamera(pxVecPos, PxQuat(m));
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

void VehiculeCamera::Update(ECameraType camType) {
	if (vehicule != nullptr) {

		PxVec3 pxVecPos;
		PxVec3 pxVecDir;

		GetPosDirVehicule(&pxVecPos, &pxVecDir, camType);

		// Update Transform objet PhysX
		PxVec3 viewY = pxVecDir.cross(PxVec3(0, 1, 0));
		viewY.normalize();
		PxVec3 rightVec = pxVecDir.cross(viewY);
		rightVec.normalize();

		const PxMat33 mat(rightVec, viewY, -pxVecDir);
		PxTransform transformCamera(pxVecPos, PxQuat(mat));
		rigidDynamic->setGlobalPose(transformCamera);

		XMVECTOR xmVecPosVehicule = XMVectorSet(-rigidDynamic->getGlobalPose().p.x, rigidDynamic->getGlobalPose().p.y, rigidDynamic->getGlobalPose().p.z, 1.0f);
		XMVECTOR xmVecDirVehicule = XMVectorSet(-rigidDynamic->getGlobalPose().q.getBasisVector2().x, rigidDynamic->getGlobalPose().q.getBasisVector2().y, rigidDynamic->getGlobalPose().q.getBasisVector2().z, 0.0f);
		
		//if		(CameraManager::GetInstance().GetCurrentCameraType() == FIRST_PERSON)	{ xmVecDirVehicule += XMVectorSet(0.0f, ORIENTATION_FIRST, 0.0f, 0.0f); }
		//else if (CameraManager::GetInstance().GetCurrentCameraType() == THIRD_PERSON)	{ xmVecDirVehicule += XMVectorSet(0.0f, ORIENTATION_THIRD, 0.0f, 0.0f); }
		//else if (CameraManager::GetInstance().GetCurrentCameraType() == BACK)			{ xmVecDirVehicule += XMVectorSet(0.0f, ORIENTATION_BACK, 0.0f, 0.0f); }

		position = xmVecPosVehicule;
		direction = XMVector3Normalize(xmVecDirVehicule);

		XMVECTOR posCenterPlanet = XMVectorSet(INIT_X_POS_PLANET, INIT_Y_POS_PLANET, INIT_Z_POS_PLANET, 1.0f);
		XMVECTOR posVehicule = XMVectorSet(-vehicule->getGlobalPose().p.x, vehicule->getGlobalPose().p.y, vehicule->getGlobalPose().p.z, 1.0f);
		up = XMVector3Normalize(posVehicule - posCenterPlanet);

		pMatView = XMMatrixLookAtLH(position, position + direction, up);
		pMatViewProj = (pMatView) * (pMatProj);
	}
}

void VehiculeCamera::GetPosDirVehicule(PxVec3* pxVecPos, PxVec3* pxVecDir, ECameraType camType) {
	if (vehicule != nullptr) {
		switch (camType) {
		case FIRST_PERSON:
			*pxVecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_FIRST, Z_DIFF_FIRST));
			*pxVecDir = vehicule->getGlobalPose().q.rotate(PxVec3(0, 0, -1));
			vehicule->isReleasable();
			break;
		case THIRD_PERSON:
			*pxVecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_THIRD, Z_DIFF_THIRD));
			*pxVecDir = vehicule->getGlobalPose().q.rotate(PxVec3(0, 0, -1));
			break;
		case BACK:
			*pxVecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_BACK, Z_DIFF_BACK));
			*pxVecDir = vehicule->getGlobalPose().q.rotate(PxVec3(0, 0, 1));
			break;
		default:
			break;
		}
	}
}