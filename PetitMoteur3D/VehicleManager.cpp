#include "stdafx.h"
#include "VehicleManager.h"

#include "MoteurWindows.h"

#include <memory>

void VehicleManager::Init() {

	// Création du mesh
	ChargeurOBJ chargeurCar;
	chargeurCar.Chargement(ParametresChargement{ "car.obj", ".\\modeles\\" });

	std::unique_ptr<ObjetMesh> pCar = std::make_unique<ObjetMesh>(chargeurCar, MoteurWindows::GetInstance().GetDispositif());
	pCar->UpdateMatScaling(XMMatrixScaling(2.0f, 2.0f, 2.0f));
	pCar->UpdateMatTranslation(XMMatrixTranslation(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z));

	// Création du Vehicle
	Vehicle* pVehicle = new Vehicle(std::move(pCar));
}

void VehicleManager::HandleInput() {
	Vehicle* pVehicle = PhysXManager::GetInstance().GetVehicleObject();

	if (CameraManager::GetInstance().GetCurrentCameraType() != FREE) {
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