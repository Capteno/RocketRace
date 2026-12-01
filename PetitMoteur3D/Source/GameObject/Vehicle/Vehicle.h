#pragma once

#include "GameObject/DynamicMeshObject.h"

#include "snippetvehicle2common/physxintegration/PhysXIntegration.h"
#include "snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h"

using namespace physx;
using namespace physx::vehicle2;
using namespace snippetvehicle2;

class Vehicle : public DynamicMeshObject
{
public:
	Vehicle();
	Vehicle(std::unique_ptr<Objet3D> _mesh);
	~Vehicle();

	
	bool initVehicle();
	void stepPhysics(float timestep);
	void Update();
	void cleanupVehicle();

	void initMaterialFrictionTable() noexcept;
	void UpdateMaterialFrictionTable(bool isOnIce);
	

	EngineDriveVehicle* GetVehiclePX() noexcept { return &gVehicle; }
	PxVec3 GetPosition() { return rigidDynamic->getGlobalPose().p; }
	PxQuat GetRotation() { return rigidDynamic->getGlobalPose().q; }
	float GetAngle() { return atan2(rigidDynamic->getGlobalPose().p.y, rigidDynamic->getGlobalPose().p.z); }
	PxReal GetDefaultMaterialFriction() const noexcept { return gPhysXDefaultMaterialFriction; }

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

	// PhysX objects
	PxPhysics* gPhysics;
	PxScene* gScene;
	PxMaterial* gMaterial;
	PxFoundation* gFoundation;

	//The vehicle with engine drivetrain
	EngineDriveVehicle gVehicle;

	//Vehicle simulation needs a simulation context
	//to store global parameters of the simulation such as 
	//gravitational acceleration.
	PxVehiclePhysXSimulationContext gVehicleSimulationContext;

	//The path to the vehicle json files to be loaded.
	const char* gVehicleDataPath = ".\\Modeles\\Global\\vehicledata";

	//The mapping between PxMaterial and friction.
	PxVehiclePhysXMaterialFriction gPhysXMaterialFrictions[16];
	PxU32 gNbPhysXMaterialFrictions = 0;
	PxReal gPhysXDefaultMaterialFriction = 1.0f;

	//Give the vehicle a name so it can be identified in PVD.
	const char* gVehicleName = "engineDrive";

	PxVec3 linearVelocity	= PxVec3(0.0f, 0.0f, 0.0f);
	PxVec3 angularVelocity	= PxVec3(0.0f, 0.0f, 0.0f);
	PxVec3 forwardVector	= PxVec3(0.0f, 0.0f, 1.0f);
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