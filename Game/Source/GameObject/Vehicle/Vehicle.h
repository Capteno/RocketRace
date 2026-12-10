#pragma once

#include "MeshObject/Object3D.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>
#include <snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h>
#include <snippetvehicle2common/physxintegration/PhysXIntegration.h>

#include <cmath>
#include <memory>

namespace RocketRace
{
	class Vehicle
	{
	public:
		Vehicle();
		Vehicle(std::unique_ptr<Object3D> newMesh);
		~Vehicle();


		bool Init();
		void StepPhysics(float timestep);
		void Update();
		void Cleanup();
		void SimulateGravity();

		void InitMaterialFrictionTable() noexcept;
		void UpdateMaterialFrictionTable(bool isOnIce);

		Object3D* GetMesh() noexcept { return mesh.get(); }
		physx::PxRigidBody* GetRigidDynamic() noexcept { return rigidBody; }
		snippetvehicle2::EngineDriveVehicle* GetVehiclePX() noexcept { return &vehicle; }
		physx::PxVec3 GetPosition() { return rigidBody->getGlobalPose().p; }
		physx::PxQuat GetRotation() { return rigidBody->getGlobalPose().q; }
		float GetAngle() { return atan2(rigidBody->getGlobalPose().p.y, rigidBody->getGlobalPose().p.z); }
		physx::PxReal GetDefaultMaterialFriction() const noexcept { return physXDefaultMaterialFriction; }

		void SetAccelKeyPressed(bool value) noexcept { isAccelKeyPressed = value; }
		void SetBrakeKeyPressed(bool value) noexcept { isBrakeKeyPressed = value; }
		void SetLeftKeyPressed(bool value) noexcept { isLeftKeyPressed = value; }
		void SetRightKeyPressed(bool value) noexcept { isRightKeyPressed = value; }

		float GetCurrentSpeed() const noexcept { return speed; }

		bool IsTakingBoost() const noexcept { return isTakingBoost; }
		void SetTakingBoost(const bool value) noexcept { isTakingBoost = value; }

		bool IsTakingSuperBoost() const noexcept { return isTakingSuperBoost; }
		void SetTakingSuperBoost(const bool value) noexcept { isTakingSuperBoost = value; }

		bool IsTakingSuperSuperBoost() const noexcept { return isTakingSuperSuperBoost; }
		void SetTakingSuperSuperBoost(const bool value) noexcept { isTakingSuperSuperBoost = value; }

		bool IsInTunnel() const noexcept { return isInTunnel; }
		void SetInTunnel(const bool value) noexcept { isInTunnel = value; }

		int GetLevel() const noexcept { return level; }
		void LevelUp() noexcept { level++; }
		void RestartLevel() noexcept { level = 1; }

	private:
		std::unique_ptr<Object3D> mesh;

		// PhysX objects
		physx::PxPhysics* physics			= nullptr;
		physx::PxScene* scene				= nullptr;
		physx::PxMaterial* material		= nullptr;
		physx::PxFoundation* foundation	= nullptr;
		physx::PxRigidBody* rigidBody		= nullptr;

		//The vehicle with engine drivetrain
		snippetvehicle2::EngineDriveVehicle vehicle;

		//Vehicle simulation needs a simulation context
		//to store global parameters of the simulation such as 
		//gravitational acceleration.
		physx::vehicle2::PxVehiclePhysXSimulationContext vehicleSimulationContext;

		//The path to the vehicle json files to be loaded.
		const std::string vehicleDataPath = DataPath("Models/Global/vehicledata");

		//The mapping between PxMaterial and friction.
		physx::vehicle2::PxVehiclePhysXMaterialFriction physXMaterialFrictions[16]{};
		physx::PxU32 physXMaterialFrictionCount = 0;
		physx::PxReal physXDefaultMaterialFriction = 1.0f;

		//Give the vehicle a name so it can be identified in PVD.
		const char* vehicleName = "engineDrive";

		physx::PxVec3 linearVelocity	= physx::PxVec3(0.0f, 0.0f, 0.0f);
		physx::PxVec3 angularVelocity	= physx::PxVec3(0.0f, 0.0f, 0.0f);
		physx::PxVec3 forwardVector	= physx::PxVec3(0.0f, 0.0f, 1.0f);
		float speed				= 0.0f;
		float forwardSpeed		= 0.0f;

		bool isAccelKeyPressed	= false;
		bool isBrakeKeyPressed	= false;
		bool isLeftKeyPressed	= false;
		bool isRightKeyPressed	= false;

		int level = 1;

		//bool isOnIce = false;
		bool isTakingBoost = false;
		bool isTakingSuperBoost = false;
		bool isTakingSuperSuperBoost = false;
		bool isInTunnel = false;

		void Boost(int maxSpeed);
		void HandleInput() noexcept;
	};
} // namespace RocketRace
