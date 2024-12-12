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

	void Update(float deltaTime);

	void initMaterialFrictionTable();
	void UpdateMaterialFrictionTable();
	bool initVehicle();

	void cleanupVehicle();

	void stepPhysics(float timestep);

	EngineDriveVehicle* GetVehiclePX() { return &gVehicle; }
	PxVec3 GetPosition() { return rigidDynamic->getGlobalPose().p; }
	PxQuat GetRotation() { return rigidDynamic->getGlobalPose().q; }
	float GetAngle() { return atan2(rigidDynamic->getGlobalPose().p.y, rigidDynamic->getGlobalPose().p.z); }

	bool GetPressKeyAccel() { return pressKeyAccel; }
	bool GetPressKeyBrake() { return pressKeyBrake; }
	bool GetPressKeyLeft() { return pressKeyLeft; }
	bool GetPressKeyRight() { return pressKeyRight; }

	void SetPressKeyAccel(bool value) { pressKeyAccel = value; }
	void SetPressKeyBrake(bool value) { pressKeyBrake = value; }
	void SetPressKeyLeft(bool value) { pressKeyLeft = value; }
	void SetPressKeyRight(bool value) { pressKeyRight = value; }

	float GetCurrentSpeed();

	bool IsOnIce() {
		return isOnIce; 
	}
	void SetIsOnIce(const bool _bool) { isOnIce = _bool; }

	void Update();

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

	bool pressKeyAccel = false;
	bool pressKeyBrake = false;
	bool pressKeyLeft = false;
	bool pressKeyRight = false;

	bool isOnIce = false;
};