#include "stdafx.h"
#include "GameObject/Vehicle/VehicleManager.h"

#include "Audio/AudioManager.h"
#include "Camera/CameraManager.h"
#include "Camera/CameraType.h"
#include "GameObject/Vehicle/Vehicle.h"
#include "Gameplay/BonusMalusManager.h"
#include "Input/InputManager.h"
#include "MeshObject/VehicleMesh.h"
#include "Resources/OBJLoader.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void VehicleManager::Init() {
		// Création du mesh
		OBJLoader loaderCar;
		loaderCar.Load(LoadParams{ "car.obj", DataPath("Models/Global/Utils/") });

		std::unique_ptr<VehicleMesh> car = std::make_unique<VehicleMesh>(loaderCar);
		car->UpdateMatScaling(XMMatrixScaling(2.0f, 2.0f, 2.0f));
		car->UpdateMatTranslation(XMMatrixTranslation(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z));

		// Création du Vehicle
		vehicle = std::make_unique<Vehicle>(std::move(car));
	}

	void VehicleManager::HandleInput() {
		if (CameraManager::GetInstance().GetCurrentCameraType() != CameraType::Free) {

			if (InputManager::GetInstance().IsKeyPressed(DIK_SPACE) && vehicle->GetCurrentSpeed() < 0.2) {
				SideUpVehicle();
			}

			if (InputManager::GetInstance().IsKeyPressed(DIK_W) || InputManager::GetInstance().IsKeyPressed(DIK_Z)) {
				vehicle->SetAccelKeyPressed(true);
			}
			else {
				vehicle->SetAccelKeyPressed(false);
			}

			if (InputManager::GetInstance().IsKeyPressed(DIK_S)) {
				vehicle->SetBrakeKeyPressed(true);
			}
			else {
				vehicle->SetBrakeKeyPressed(false);
			}

			if (InputManager::GetInstance().IsKeyPressed(DIK_A) || InputManager::GetInstance().IsKeyPressed(DIK_Q)) {
				vehicle->SetLeftKeyPressed(true);
			}
			else {
				vehicle->SetLeftKeyPressed(false);
			}

			if (InputManager::GetInstance().IsKeyPressed(DIK_D)) {
				vehicle->SetRightKeyPressed(true);
			}
			else {
				vehicle->SetRightKeyPressed(false);
			}

			if (InputManager::GetInstance().IsKeyReleased(DIK_C)) {
				AudioManager::GetInstance().PlayLoadedEvent("event:/Event/Klaxon");
			}

#ifdef _DEBUG
			// Touches de test : déclenchent les bonus/malus sans les ramasser
			if (InputManager::GetInstance().IsKeyReleased(DIK_1)) {
				BonusMalusManager::GetInstance().Pixelation();
			}

			if (InputManager::GetInstance().IsKeyReleased(DIK_2)) {
				BonusMalusManager::GetInstance().RainbowOutline();
			}

			if (InputManager::GetInstance().IsKeyReleased(DIK_3)) {
				BonusMalusManager::GetInstance().Night();
			}

			if (InputManager::GetInstance().IsKeyReleased(DIK_4)) {
				BonusMalusManager::GetInstance().Resize();
			}

			if (InputManager::GetInstance().IsKeyReleased(DIK_5)) {
				BonusMalusManager::GetInstance().Boost(BoostTier::Boost);
			}
#endif
		}
		else {
			// En caméra libre, ZQSD déplace la caméra : la voiture relâche les touches qu'elle tenait au changement de caméra
			vehicle->SetAccelKeyPressed(false);
			vehicle->SetBrakeKeyPressed(false);
			vehicle->SetLeftKeyPressed(false);
			vehicle->SetRightKeyPressed(false);
		}
	}

	// ==================================================================================================================================================== //
	// ==================================================================== ACCESSEURS ==================================================================== //
	// ==================================================================================================================================================== //

	XMMATRIX VehicleManager::GetWheelRotation(Wheel wheel)
	{
		PxShape* shape = nullptr;
		vehicle->GetRigidDynamic()->getShapes(&shape, 1, static_cast<PxU32>(wheel));

		PxQuat wheelQuat = shape->getLocalPose().q;

		XMVECTOR wheelRotationQuaternion = XMVectorSet(wheelQuat.x, -wheelQuat.y, -wheelQuat.z, wheelQuat.w);

		XMMATRIX matRotation = XMMatrixRotationQuaternion(wheelRotationQuaternion);

		return matRotation;
	}

	// ==================================================================================================================================================== //
	// ===================================================================== PRIVÉES ====================================================================== //
	// ==================================================================================================================================================== //

	// Remet le véhicule droit : aligne son axe vertical sur la normale de la planète à sa position
	void VehicleManager::SideUpVehicle() {
		const PxVec3 vehiclePosition = vehicle->GetRigidDynamic()->getGlobalPose().p;
		const PxVec3 upDirection = vehiclePosition.getNormalized();
		const PxVec3 vehicleUp = vehicle->GetRigidDynamic()->getGlobalPose().q.getBasisVector1();
		const PxVec3 rotationAxis = vehicleUp.cross(upDirection);

		if (rotationAxis.magnitudeSquared() > 0) {
			const float angle = PxAcos(vehicleUp.dot(upDirection));

			const PxQuat rotationToAlign(angle, rotationAxis.getNormalized());
			const PxQuat newRotation = rotationToAlign * vehicle->GetRigidDynamic()->getGlobalPose().q;

			const PxTransform newTransform(vehiclePosition, newRotation);
			vehicle->GetRigidDynamic()->setGlobalPose(newTransform);
		}
	}
} // namespace RocketRace
