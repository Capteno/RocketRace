#include "stdafx.h"
#include "GameObject/Vehicle/VehicleManager.h"

#include "Camera/CameraType.h"
#include "Core/WindowsEngine.h"
#include "GameObject/Vehicle/Vehicle.h"
#include "MeshObject/VehicleMesh.h"
#include "Resources/OBJLoader.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	void VehicleManager::Init() {

		// Création du mesh
		OBJLoader loaderCar;
		loaderCar.Load(LoadParams{ "car.obj", DataPath("Models/Global/Utils/") });

		std::unique_ptr<VehicleMesh> pCar = std::make_unique<VehicleMesh>(loaderCar, WindowsEngine::GetInstance().GetDevice());
		pCar->UpdateMatScaling(XMMatrixScaling(2.0f, 2.0f, 2.0f));
		pCar->UpdateMatTranslation(XMMatrixTranslation(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z));

		// Création du Vehicle
		pVehicle = std::make_unique<Vehicle>(std::move(pCar));
	}

	void VehicleManager::HandleInput() {
		if (CameraManager::GetInstance().GetCurrentCameraType() != CameraType::Free) {

			if (InputManager::GetInstance().IsKeyPressed(DIK_SPACE) && pVehicle->GetCurrentSpeed() < 0.2) {
				SideUpVehicle();
			}
			if (InputManager::GetInstance().IsKeyPressed(DIK_W) || InputManager::GetInstance().IsKeyPressed(DIK_Z)) {
				pVehicle->SetPressKeyAccel(true);
			}
			else {
				pVehicle->SetPressKeyAccel(false);
			}
			if (InputManager::GetInstance().IsKeyPressed(DIK_S)) {
				pVehicle->SetPressKeyBrake(true);
			}
			else {
				pVehicle->SetPressKeyBrake(false);
			}
			if (InputManager::GetInstance().IsKeyPressed(DIK_A) || InputManager::GetInstance().IsKeyPressed(DIK_Q)) {
				pVehicle->SetPressKeyLeft(true);
			}
			else {
				pVehicle->SetPressKeyLeft(false);
			}
			if (InputManager::GetInstance().IsKeyPressed(DIK_D)) {
				pVehicle->SetPressKeyRight(true);
			}
			else {
				pVehicle->SetPressKeyRight(false);
			}

			if (InputManager::GetInstance().IsKeyReleased(DIK_C)) {
				AudioManager::GetInstance().PlayLoadedEvent("event:/Event/Klaxon");
			}
			if (InputManager::GetInstance().IsKeyReleased(DIK_1)) {
				BonusMalusManager::GetInstance().Pixelisation();
			}
			if (InputManager::GetInstance().IsKeyReleased(DIK_2)) {
				BonusMalusManager::GetInstance().ColorEffect();
			}
			if (InputManager::GetInstance().IsKeyReleased(DIK_3)) {
				BonusMalusManager::GetInstance().Night();
			}
			if (InputManager::GetInstance().IsKeyReleased(DIK_4)) {
				BonusMalusManager::GetInstance().Resize();
			}
			if (InputManager::GetInstance().IsKeyReleased(DIK_5)) {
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
} // namespace RocketRace
