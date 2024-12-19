#pragma once

#include "DynamicMeshObject.h"

#include "../../physx/snippets/snippetvehicle2common/physxintegration/PhysXIntegration.h"
#include "../../physx/snippets/snippetvehicle2common/enginedrivetrain/EngineDriveTrain.h"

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

	void initMaterialFrictionTable();
	void UpdateMaterialFrictionTable(bool isOnIce);
	

	EngineDriveVehicle* GetVehiclePX() { return &gVehicle; }
	PxVec3 GetPosition() { return rigidDynamic->getGlobalPose().p; }
	PxQuat GetRotation() { return rigidDynamic->getGlobalPose().q; }
	float GetAngle() { return atan2(rigidDynamic->getGlobalPose().p.y, rigidDynamic->getGlobalPose().p.z); }
	PxReal GetDefaultMaterialFriction() { return gPhysXDefaultMaterialFriction; }

	void SetPressKeyAccel(bool value) { pressKeyAccel = value; }
	void SetPressKeyBrake(bool value) { pressKeyBrake = value; }
	void SetPressKeyLeft(bool value) { pressKeyLeft = value; }
	void SetPressKeyRight(bool value) { pressKeyRight = value; }

	float Vehicle::GetCurrentSpeed() { return speed; }

	//bool IsOnIce() { return isOnIce; }

	bool const IsTakingBoost() { return isTakingBoost; }
	void SetIsTakingBoost(const bool _bool) { isTakingBoost = _bool; }

	bool const IsTakingSuperBoost() { return isTakingSuperBoost; }
	void SetIsTakingSuperBoost(const bool _bool) { isTakingSuperBoost = _bool; }

	bool const IsTakingSuperSuperBoost() { return isTakingSuperSuperBoost; }
	void SetIsTakingSuperSuperBoost(const bool _bool) { isTakingSuperSuperBoost = _bool; }

	bool const IsInTunnel() { return isInTunnel; }
	void SetIsInTunnel(const bool _bool) { isInTunnel = _bool; }

	unsigned int const GetLevel() { return level; }
	void LevelUp() { level++; }
	void RestartLevel() { level = 1; }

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
	//const char* gVehicleDataPath = ".\\snippets\\media\\vehicledata\\";
	const char* gVehicleDataPath = "..\\physx\\snippets\\media\\vehicledata";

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

	unsigned int level = 1;

	//bool isOnIce = false;
	bool isTakingBoost = false;
	bool isTakingSuperBoost = false;
	bool isTakingSuperSuperBoost = false;
	bool isInTunnel = false;

	void Boost(int maxSpeed);
	void HandleInput();
};