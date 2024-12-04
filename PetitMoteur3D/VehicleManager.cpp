#include "stdafx.h"
#include "VehicleManager.h"

#include "MoteurWindows.h"
#include "VehicleMesh.h"

#include <memory>

void VehicleManager::Init() {

	// Création du mesh
	ChargeurOBJ chargeurCar;
	chargeurCar.Chargement(ParametresChargement{ "car.obj", ".\\modeles\\Global\\Utils\\" });

	std::unique_ptr<VehicleMesh> pCar = std::make_unique<VehicleMesh>(chargeurCar, MoteurWindows::GetInstance().GetDispositif());
	pCar->UpdateMatScaling(XMMatrixScaling(2.0f, 2.0f, 2.0f));
	//pCar->UpdateMatScaling(XMMatrixScaling(1.8f, 2.0f, 2.4f));
	pCar->UpdateMatTranslation(XMMatrixTranslation(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z));

	// Création du Vehicle
	pVehicle = new Vehicle(std::move(pCar));
}

void VehicleManager::HandleInput() {
	Vehicle* pVehicle = VehicleManager::GetInstance().GetVehicle();

	if (CameraManager::GetInstance().GetCurrentCameraType() != FREE) {

		if (InputManager::GetInstance()->ToucheAppuyee(DIK_SPACE) && pVehicle->GetCurrentSpeed() < 0.1) {
			SideUpVehicle();
		}
		if ((InputManager::GetInstance()->ToucheAppuyee(DIK_W) || InputManager::GetInstance()->ToucheAppuyee(DIK_Z))) {
			auto i = InputManager::GetInstance();
			pVehicle->SetPressKeyAccel(true);
		}
		else {
			pVehicle->SetPressKeyAccel(false);
		}
		if (InputManager::GetInstance()->ToucheAppuyee(DIK_S)) {
			pVehicle->SetPressKeyBrake(true);
		}
		else {
			pVehicle->SetPressKeyBrake(false);
		}
		if (InputManager::GetInstance()->ToucheAppuyee(DIK_A) || InputManager::GetInstance()->ToucheAppuyee(DIK_Q)) {
			pVehicle->SetPressKeyLeft(true);
		}
		else {
			pVehicle->SetPressKeyLeft(false);
		}
		if (InputManager::GetInstance()->ToucheAppuyee(DIK_D)) {
			pVehicle->SetPressKeyRight(true);
		}
		else {
			pVehicle->SetPressKeyRight(false);
		}
	}
}

void VehicleManager::SideUpVehicle() {
	const PxVec3 vehiclePosition = pVehicle->GetRigidDynamic()->getGlobalPose().p;
	const PxVec3 upDirection = vehiclePosition.getNormalized();
	const PxVec3 vehicleUp = pVehicle->GetRigidDynamic()->getGlobalPose().q.getBasisVector1();
	const PxVec3 rotationAxis = vehicleUp.cross(upDirection);	// Calculer l'axe de rotation (produit vectoriel)

	if (rotationAxis.magnitudeSquared() > 0) {
		const float angle = PxAcos(vehicleUp.dot(upDirection));	// Calculer l'angle de rotation (produit scalaire)

		const PxQuat rotationToAlign(angle, rotationAxis.getNormalized());
		const PxQuat newRotation = rotationToAlign * pVehicle->GetRigidDynamic()->getGlobalPose().q;

		const PxTransform newTransform(vehiclePosition, newRotation);
		pVehicle->GetRigidDynamic()->setGlobalPose(newTransform);
	}
}

XMMATRIX VehicleManager::GetFrontLeftWheelRotation() {
	PxShape* shape;
	pVehicle->GetRigidDynamic()->getShapes(&shape, 1, 2);

	PxQuat wheelQuat = shape->getLocalPose().q;

	XMVECTOR wheelRotationQuaternion = XMVectorSet(wheelQuat.x, -wheelQuat.y, -wheelQuat.z, wheelQuat.w);

	XMMATRIX matRotation = XMMatrixRotationQuaternion(wheelRotationQuaternion);

	return matRotation;
}

XMMATRIX VehicleManager::GetFrontRightWheelRotation() {
	PxShape* shape;
	pVehicle->GetRigidDynamic()->getShapes(&shape, 1, 1);

	PxQuat wheelQuat = shape->getLocalPose().q;

	XMVECTOR wheelRotationQuaternion = XMVectorSet(wheelQuat.x, -wheelQuat.y, -wheelQuat.z, wheelQuat.w);

	XMMATRIX matRotation = XMMatrixRotationQuaternion(wheelRotationQuaternion);

	return matRotation;
}

XMMATRIX VehicleManager::GetBackLeftWheelRotation() {
	PxShape* shape;
	pVehicle->GetRigidDynamic()->getShapes(&shape, 1, 4);

	PxQuat wheelQuat = shape->getLocalPose().q;

	XMVECTOR wheelRotationQuaternion = XMVectorSet(wheelQuat.x, -wheelQuat.y, -wheelQuat.z, wheelQuat.w);

	XMMATRIX matRotation = XMMatrixRotationQuaternion(wheelRotationQuaternion);

	return matRotation;
}

XMMATRIX VehicleManager::GetBackRightWheelRotation() {
	PxShape* shape;
	pVehicle->GetRigidDynamic()->getShapes(&shape, 1, 3);

	PxQuat wheelQuat = shape->getLocalPose().q;

	XMVECTOR wheelRotationQuaternion = XMVectorSet(wheelQuat.x, -wheelQuat.y, -wheelQuat.z, wheelQuat.w);

	XMMATRIX matRotation = XMMatrixRotationQuaternion(wheelRotationQuaternion);

	return matRotation;
}

void VehicleManager::CleanUp() {
	if (pVehicle != nullptr) {
		delete pVehicle;
		pVehicle = nullptr;
	}
}