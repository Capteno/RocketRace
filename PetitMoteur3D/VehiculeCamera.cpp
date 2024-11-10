#include "stdafx.h"
#include "VehiculeCamera.h"
#include "CameraManager.h"
#include "TypeObject.h"

VehiculeCamera::VehiculeCamera(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidBody* _vehicule) {
	Init(up_in, largeur, hauteur, camType, _vehicule);
}

void VehiculeCamera::Init(const XMVECTOR& up_in, float largeur, float hauteur, ECameraType camType, PxRigidBody* _vehicule) {
	if (_vehicule != nullptr) {
		vehicule = _vehicule;

		PxVec3 pxVecPos;
		PxVec3 pxVecDir;

		GetPosDirCamera(&pxVecPos, &pxVecDir, camType);
		InitPhysXCamera(pxVecPos, pxVecDir, camType);

		const XMVECTOR xmVecPosVehicule = XMVectorSet(-rigidDynamic->getGlobalPose().p.x, rigidDynamic->getGlobalPose().p.y, rigidDynamic->getGlobalPose().p.z, 1.0f);
		//const XMVECTOR xmVecPosVehicule = XMVectorSet(-pxVecPos.x, pxVecPos.y, pxVecPos.z, 1.0f);
		const XMVECTOR xmVecDirVehicule = XMVectorSet(rigidDynamic->getGlobalPose().q.x, rigidDynamic->getGlobalPose().q.y, -rigidDynamic->getGlobalPose().q.z, rigidDynamic->getGlobalPose().q.w);
		//const XMVECTOR xmVecDirVehicule = XMVectorSet(pxVecDir.x, pxVecDir.y, -pxVecDir.z, 0.0f);

		position = xmVecPosVehicule;
		direction = XMVector3Normalize(xmVecDirVehicule);
		up = XMVector3Normalize(up_in);

		pMatView = XMMatrixLookAtLH(xmVecPosVehicule, xmVecPosVehicule + xmVecDirVehicule, up_in);
		ChangeSize(largeur, hauteur, camType);
	}
}

void VehiculeCamera::InitPhysXCamera(PxVec3 pxVecPos, PxVec3 pxVecDir, ECameraType camType) {
	PxVec3 viewY = pxVecDir.cross(PxVec3(0, 1, 0));
	const PxMat33 m(pxVecDir.cross(viewY), viewY, -pxVecDir);
	PxTransform transformCamera(pxVecPos, PxQuat(m));
	rigidDynamic = PhysicsManager::GetInstance().GetPhysics()->createRigidDynamic(transformCamera);
	if (rigidDynamic) {
		PxShape* pShapeCamera = PhysicsManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(X_PHYSX_CAMERA, Y_PHYSX_CAMERA, Z_PHYSX_CAMERA)), *PhysicsManager::GetInstance().GetMaterial());
		if (pShapeCamera) {
			PxFilterData cameraFilterData;
			cameraFilterData.word0 = STypeObject::eCamera;
			pShapeCamera->setSimulationFilterData(cameraFilterData);
			rigidDynamic->attachShape(*pShapeCamera);
			pShapeCamera->release();
		}
		if(camType == CameraManager::GetInstance().GetCurrentCameraType())
			PhysicsManager::GetInstance().GetScene()->addActor(*rigidDynamic);
	}
}

void VehiculeCamera::Update(ECameraType camType) {
	if (vehicule != nullptr) {

		PxVec3 pxVecPos;
		PxVec3 pxVecDir;

		GetPosDirCamera(&pxVecPos, &pxVecDir, camType);

		// Update Trasnform objet PhysX
		PxVec3 viewY = pxVecDir.cross(PxVec3(0, 1, 0));
		viewY.normalize(); // Normalisation de viewY
		PxVec3 rightVec = pxVecDir.cross(viewY);
		rightVec.normalize(); // Normalisation du vecteur droit

		const PxMat33 mat(rightVec, viewY, -pxVecDir);
		PxTransform transformCamera(pxVecPos, PxQuat(mat));
		rigidDynamic->setGlobalPose(transformCamera);

		//const XMVECTOR xmVecPosVehicule = XMVectorSet(-rigidDynamic->getGlobalPose().p.x, rigidDynamic->getGlobalPose().p.y, rigidDynamic->getGlobalPose().p.z, 1.0f);
		const XMVECTOR xmVecPosVehicule = XMVectorSet(-pxVecPos.x, pxVecPos.y, pxVecPos.z, 1.0f);
		//const XMVECTOR xmVecDirVehicule = XMVectorSet(rigidDynamic->getGlobalPose().q.x, rigidDynamic->getGlobalPose().q.y, -rigidDynamic->getGlobalPose().q.z, rigidDynamic->getGlobalPose().q.w);
		const XMVECTOR xmVecDirVehicule = XMVectorSet(pxVecDir.x, -pxVecDir.y, -pxVecDir.z, 0.0f);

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