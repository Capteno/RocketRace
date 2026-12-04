#include "stdafx.h"
#include "GameObject/Vehicle/VehicleManager.h"

#include "Camera/CameraType.h"
#include "Core/MoteurWindows.h"
#include "GameObject/Vehicle/Vehicle.h"
#include "MeshObject/VehicleMesh.h"
#include "Ressource/ChargeurOBJ.h"
#include "Utils/Constantes.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;

namespace PM3D
{
	void VehicleManager::Init() {

		// Création du mesh
		ChargeurOBJ chargeurCar;
		chargeurCar.Chargement(ParametresChargement{ "car.obj", ".\\Modeles\\Global\\Utils\\" });

		std::unique_ptr<VehicleMesh> pCar = std::make_unique<VehicleMesh>(chargeurCar, MoteurWindows::GetInstance().GetDispositif());
		pCar->UpdateMatScaling(XMMatrixScaling(2.0f, 2.0f, 2.0f));
		pCar->UpdateMatTranslation(XMMatrixTranslation(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z));

		// Création du Vehicle
		pVehicle = std::make_unique<Vehicle>(std::move(pCar));
	}

	void VehicleManager::HandleInput() {
		if (CameraManager::GetInstance().GetCurrentCameraType() != FREE) {

			if (InputManager::GetInstance().ToucheAppuyee(DIK_SPACE) && pVehicle->GetCurrentSpeed() < 0.2) {
				SideUpVehicle();
			}
			if (InputManager::GetInstance().ToucheAppuyee(DIK_W) || InputManager::GetInstance().ToucheAppuyee(DIK_Z)) {
				pVehicle->SetPressKeyAccel(true);
			}
			else {
				pVehicle->SetPressKeyAccel(false);
			}
			if (InputManager::GetInstance().ToucheAppuyee(DIK_S)) {
				pVehicle->SetPressKeyBrake(true);
			}
			else {
				pVehicle->SetPressKeyBrake(false);
			}
			if (InputManager::GetInstance().ToucheAppuyee(DIK_A) || InputManager::GetInstance().ToucheAppuyee(DIK_Q)) {
				pVehicle->SetPressKeyLeft(true);
			}
			else {
				pVehicle->SetPressKeyLeft(false);
			}
			if (InputManager::GetInstance().ToucheAppuyee(DIK_D)) {
				pVehicle->SetPressKeyRight(true);
			}
			else {
				pVehicle->SetPressKeyRight(false);
			}

			if (InputManager::GetInstance().ToucheRelachee(DIK_C)) {
				AudioManager::GetInstance().PlayLoadedEvent("event:/Event/Klaxon");
			}
			if (InputManager::GetInstance().ToucheRelachee(DIK_1)) {
				BonusMalusManager::GetInstance().Pixelisation();
			}
			if (InputManager::GetInstance().ToucheRelachee(DIK_2)) {
				BonusMalusManager::GetInstance().ColorEffect();
			}
			if (InputManager::GetInstance().ToucheRelachee(DIK_3)) {
				BonusMalusManager::GetInstance().Night();
			}
			if (InputManager::GetInstance().ToucheRelachee(DIK_4)) {
				BonusMalusManager::GetInstance().Resize();
			}
			if (InputManager::GetInstance().ToucheRelachee(DIK_5)) {
				BonusMalusManager::GetInstance().Boost();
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

	XMMATRIX VehicleManager::GetWheelRotation(Wheel wheel)
	{
		PxShape* shape;
		pVehicle->GetRigidDynamic()->getShapes(&shape, 1, wheel);

		PxQuat wheelQuat = shape->getLocalPose().q;

		XMVECTOR wheelRotationQuaternion = XMVectorSet(wheelQuat.x, -wheelQuat.y, -wheelQuat.z, wheelQuat.w);

		XMMATRIX matRotation = XMMatrixRotationQuaternion(wheelRotationQuaternion);

		return matRotation;
	}

	void VehicleManager::CleanUp() noexcept {
		pVehicle.reset();
	}
} // namespace PM3D
