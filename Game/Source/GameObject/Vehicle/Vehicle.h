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
		Vehicle(std::unique_ptr<Object3D> _mesh);
		~Vehicle();


		bool Init();
		void StepPhysics(float timestep);
		void Update();
		void Cleanup();
		void SimulateGravity();

		void initMaterialFrictionTable() noexcept;
		void UpdateMaterialFrictionTable(bool isOnIce);

		Object3D* GetMesh() noexcept { return mesh.get(); }
		physx::PxRigidBody* GetRigidDynamic() noexcept { return rigidBody; }
		snippetvehicle2::EngineDriveVehicle* GetVehiclePX() noexcept { return &gVehicle; }
		physx::PxVec3 GetPosition() { return rigidBody->getGlobalPose().p; }
		physx::PxQuat GetRotation() { return rigidBody->getGlobalPose().q; }
		float GetAngle() { return atan2(rigidBody->getGlobalPose().p.y, rigidBody->getGlobalPose().p.z); }
		physx::PxReal GetDefaultMaterialFriction() const noexcept { return gPhysXDefaultMaterialFriction; }

		void SetPressKeyAccel(bool value) noexcept { pressKeyAccel = value; }
		void SetPressKeyBrake(bool value) noexcept { pressKeyBrake = value; }
		void SetPressKeyLeft(bool value) noexcept { pressKeyLeft = value; }
		void SetPressKeyRight(bool value) noexcept { pressKeyRight = value; }

		float GetCurrentSpeed() const noexcept { return speed; }

		bool IsTakingBoost() const noexcept { return isTakingBoost; }
		void SetIsTakingBoost(const bool _bool) noexcept { isTakingBoost = _bool; }

		bool IsTakingSuperBoost() const noexcept { return isTakingSuperBoost; }
		void SetIsTakingSuperBoost(const bool _bool) noexcept { isTakingSuperBoost = _bool; }

		bool IsTakingSuperSuperBoost() const noexcept { return isTakingSuperSuperBoost; }
		void SetIsTakingSuperSuperBoost(const bool _bool) noexcept { isTakingSuperSuperBoost = _bool; }

		bool IsInTunnel() const noexcept { return isInTunnel; }
		void SetIsInTunnel(const bool _bool) noexcept { isInTunnel = _bool; }

		int GetLevel() const noexcept { return level; }
		void LevelUp() noexcept { level++; }
		void RestartLevel() noexcept { level = 1; }

	private:
		std::unique_ptr<Object3D> mesh;

		// PhysX objects
		physx::PxPhysics* gPhysics			= nullptr;
		physx::PxScene* gScene				= nullptr;
		physx::PxMaterial* gMaterial		= nullptr;
		physx::PxFoundation* gFoundation	= nullptr;
		physx::PxRigidBody* rigidBody		= nullptr;

		//The vehicle with engine drivetrain
		snippetvehicle2::EngineDriveVehicle gVehicle;

		//Vehicle simulation needs a simulation context
		//to store global parameters of the simulation such as 
		//gravitational acceleration.
		physx::vehicle2::PxVehiclePhysXSimulationContext gVehicleSimulationContext;

		//The path to the vehicle json files to be loaded.
		const std::string gVehicleDataPath = DataPath("Models/Global/vehicledata");

		//The mapping between PxMaterial and friction.
		physx::vehicle2::PxVehiclePhysXMaterialFriction gPhysXMaterialFrictions[16]{};
		physx::PxU32 gNbPhysXMaterialFrictions = 0;
		physx::PxReal gPhysXDefaultMaterialFriction = 1.0f;

		//Give the vehicle a name so it can be identified in PVD.
		const char* gVehicleName = "engineDrive";

		physx::PxVec3 linearVelocity	= physx::PxVec3(0.0f, 0.0f, 0.0f);
		physx::PxVec3 angularVelocity	= physx::PxVec3(0.0f, 0.0f, 0.0f);
		physx::PxVec3 forwardVector	= physx::PxVec3(0.0f, 0.0f, 1.0f);
		float speed				= 0.0f;
		float forwardSpeed		= 0.0f;

		bool pressKeyAccel	= false;
		bool pressKeyBrake	= false;
		bool pressKeyLeft	= false;
		bool pressKeyRight	= false;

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
