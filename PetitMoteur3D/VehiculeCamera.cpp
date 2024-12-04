#include "stdafx.h"
#include "VehiculeCamera.h"
#include "CameraManager.h"
#include "VehicleManager.h"
#include "GameObject/TypeObject.h"

VehiculeCamera::VehiculeCamera(float largeur, float hauteur, ECameraType camType, PxRigidBody* _vehicule) {
	if (_vehicule != nullptr) { Init(largeur, hauteur, camType, _vehicule); }
}

void VehiculeCamera::Init(float largeur, float hauteur, ECameraType _camType, PxRigidBody* _vehicule) {
	if (_vehicule != nullptr) {
		vehicule = _vehicule;
		camType = _camType;

		InitPhysXCamera();

		Update();

		UpdateSize(largeur, hauteur);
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

				pShapeCamera->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE, true);
				pShapeCamera->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
				pShapeCamera->setFlag(PxShapeFlag::eTRIGGER_SHAPE, false);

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
		// ==================== PhysX ====================
		PxTransform transformCamera;

		const PxReal AngularVeloM = vehicule->getAngularVelocity().magnitude();


		if (AngularVeloM < 2.2f) {
			transformCamera = GetTransformCamera();
		}
		else {
			transformCamera = GetTransformCameraBrusque();
		}

		rigidDynamic->setGlobalPose(transformCamera);
		if (camType == LEVEL) {
			float xPos = -rigidDynamic->getGlobalPose().p.x, yPos = rigidDynamic->getGlobalPose().p.y, zPos = rigidDynamic->getGlobalPose().p.z;
			float xDir = -xPos, yDir = -yPos, zDir = -zPos;

			position = XMVectorSet(xPos, yPos, zPos, 1.0f);
			up = XMVectorSet(-rigidDynamic->getGlobalPose().q.getBasisVector1().x, rigidDynamic->getGlobalPose().q.getBasisVector1().y, rigidDynamic->getGlobalPose().q.getBasisVector1().z, 1.0f);
			direction = XMVectorSet(xDir, yDir, zDir, 1.0f);

			pMatView = XMMatrixLookAtLH(position, position + direction, up);
			pMatViewProj = (pMatView) * (pMatProj);
			return;
		}
		// ==================== DirectX ====================
		float xPos = -rigidDynamic->getGlobalPose().p.x, yPos = rigidDynamic->getGlobalPose().p.y, zPos = rigidDynamic->getGlobalPose().p.z;
		float xDir = -rigidDynamic->getGlobalPose().q.getBasisVector2().x, yDir = rigidDynamic->getGlobalPose().q.getBasisVector2().y, zDir = rigidDynamic->getGlobalPose().q.getBasisVector2().z;

		if (CameraManager::GetInstance().IsContactThirdCam()) {
			xPos = -CameraManager::GetInstance().GetUpdatedThirdCamPose().x;
			yPos = CameraManager::GetInstance().GetUpdatedThirdCamPose().y;
			zPos = CameraManager::GetInstance().GetUpdatedThirdCamPose().z;

			xDir = (-VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p.x) - xPos;
			yDir = (VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p.y) - yPos;
			zDir = (VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p.z) - zPos;
		}
		else if (CameraManager::GetInstance().IsContactBackCam()) {
			xPos = -CameraManager::GetInstance().GetUpdatedBackCamPose().x;
			yPos = CameraManager::GetInstance().GetUpdatedBackCamPose().y;
			zPos = CameraManager::GetInstance().GetUpdatedBackCamPose().z;

			xDir = (-VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p.x) - xPos;
			yDir = (VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p.y) - yPos;
			zDir = (VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p.z) - zPos;
		}

		position = XMVectorSet(xPos, yPos, zPos, 1.0f);
		up = XMVectorSet(-rigidDynamic->getGlobalPose().q.getBasisVector1().x, rigidDynamic->getGlobalPose().q.getBasisVector1().y, rigidDynamic->getGlobalPose().q.getBasisVector1().z, 1.0f);
		direction = XMVector3Normalize(XMVectorSet(xDir, yDir, zDir, 1.0f));

		pMatView = XMMatrixLookAtLH(position, position + direction, up);
		pMatViewProj = (pMatView) * (pMatProj);
	}
}

PxTransform VehiculeCamera::GetTransformCamera() {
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
			//vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_LEVEL, Z_DIFF_LEVEL));
			vecPos = vehicule->getGlobalPose().p.getNormalized()* (RADIUS_PLANET + Y_DIFF_LEVEL);
			mat = PxMat33(b0, b2, -b1);
			break;

		default:
			break;
		}
		
		return PxTransform(vecPos, PxQuat(mat));
	}
	return PxTransform(vecPos, PxQuat(mat));
}

PxTransform VehiculeCamera::GetTransformCameraBrusque() {
	if (!rigidDynamic || !vehicule) {
		return PxTransform(PxVec3(0, 0, 0), PxQuat(PxIdentity));
	}

	PxVec3 cameraPosition = rigidDynamic->getGlobalPose().p;
	PxVec3 vehiclePosition = vehicule->getGlobalPose().p;

	PxVec3 upVector = cameraPosition - PxVec3(0, 0, 0);
	upVector.normalize();

	if ((vehiclePosition - cameraPosition).normalize() > 36.0f) {
		cameraPosition += (vehiclePosition - cameraPosition) * 0.00001f;
		cameraPosition += upVector * 0.0001f;
	}
	


	PxVec3 directionToVehicle = (vehiclePosition - cameraPosition).getNormalized();

	

	PxVec3 rightVector = directionToVehicle.cross(upVector).getNormalized();
	PxVec3 adjustedUpVector = rightVector.cross(directionToVehicle).getNormalized();

	PxMat33 rotationMatrix(-rightVector, adjustedUpVector, directionToVehicle);
	PxQuat orientation(rotationMatrix);

	

	return PxTransform(cameraPosition, orientation);
}
