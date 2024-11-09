#pragma once

#include "DynamicMeshObject.h"

#include "../physx/snippets/snippetvehicle2common/physxintegration/PhysXIntegration.h"

using namespace physx;
using namespace physx::vehicle2;
using namespace snippetvehicle2;

class VehicleObject : public DynamicMeshObject
{


public:
	VehicleObject();
	~VehicleObject();

	void Update(float deltaTime);
	void Draw();

	void initMaterialFrictionTable();
	bool initVehicle();

	void cleanupVehicle();

	void stepPhysics(float timestep);


private:
	

};