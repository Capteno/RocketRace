#include "stdafx.h"

#include "Vehicle.h"

#include "PhysicsManager.h"
#include "RenderManager.h"
#include "TypeObject.h"

#include "../physx/snippets/snippetvehicle2common/physxintegration/PhysXIntegration.h"





using namespace physx;
using namespace physx::vehicle2;
using namespace snippetvehicle2;

VehicleObject::VehicleObject()
{
	gPhysics = PhysicsManager::GetInstance().GetPhysics();
	gScene = PhysicsManager::GetInstance().GetScene();
	gMaterial = PhysicsManager::GetInstance().GetMaterial();
}

VehicleObject::VehicleObject(std::unique_ptr<CObjet3D> _mesh) {
	SetMesh(std::move(_mesh));

	gPhysics = PhysicsManager::GetInstance().GetPhysics();
	gScene = PhysicsManager::GetInstance().GetScene();
	gMaterial = PhysicsManager::GetInstance().GetMaterial();

	initMaterialFrictionTable();
	initVehicle();

	rigidDynamic = gVehicle.mPhysXState.physxActor.rigidBody;
	PhysicsManager::GetInstance().AddDynamicObject(this);
	PhysicsManager::GetInstance().SetVehicleObject(this);
	RenderManager::GetInstance().AddMeshObject(this);
}

VehicleObject::~VehicleObject()
{
}

void VehicleObject::Update(float deltaTime)
{
}

void VehicleObject::Draw()
{
}

void VehicleObject::initMaterialFrictionTable()
{
	//Each physx material can be mapped to a tire friction value on a per tire basis.
	//If a material is encountered that is not mapped to a friction value, the friction value used is the specified default value.
	//In this snippet there is only a single material so there can only be a single mapping between material and friction.
	//In this snippet the same mapping is used by all tires.
	gPhysXMaterialFrictions[0].friction = 1.0f;
	gPhysXMaterialFrictions[0].material = gMaterial;
	gPhysXDefaultMaterialFriction = 1.0f;
	gNbPhysXMaterialFrictions = 1;
}

bool VehicleObject::initVehicle()
{
	//Load the params from json or set directly.
	if (!readBaseParamsFromJsonFile(gVehicleDataPath, "Base.json", gVehicle.mBaseParams))
		return false;
	setPhysXIntegrationParams(gVehicle.mBaseParams.axleDescription,
		gPhysXMaterialFrictions, gNbPhysXMaterialFrictions, gPhysXDefaultMaterialFriction,
		gVehicle.mPhysXParams);
	if (!readEngineDrivetrainParamsFromJsonFile(gVehicleDataPath, "EngineDrive.json",
		gVehicle.mEngineDriveParams))
		return false;

	//Set the states to default.
	if (!gVehicle.initialize(*gPhysics, PxCookingParams(PxTolerancesScale()), *gMaterial, EngineDriveVehicle::eDIFFTYPE_FOURWHEELDRIVE))
	{
		return false;
	}

	//Apply a start pose to the physx actor and add it to the physx scene.
	PxTransform pose(PxVec3(0.0f, 120.0f, 0.0f), PxQuat(PxIdentity));

	

	for (PxU32 i = 0; i < gVehicle.mPhysXState.physxActor.rigidBody->getNbShapes(); i++)
	{
		PxFilterData vehiculeFilterData;
		vehiculeFilterData.word0 = STypeObject::eVehicule;
		PxShape* shape = NULL;
		gVehicle.mPhysXState.physxActor.rigidBody->getShapes(&shape, 1, i);
		shape->setSimulationFilterData(vehiculeFilterData);
		shape->release();
	}

	gVehicle.setUpActor(*gScene, pose, gVehicleName);

	//Set the vehicle in 1st gear.
	gVehicle.mEngineDriveState.gearboxState.currentGear = gVehicle.mEngineDriveParams.gearBoxParams.neutralGear + 1;
	gVehicle.mEngineDriveState.gearboxState.targetGear = gVehicle.mEngineDriveParams.gearBoxParams.neutralGear + 1;

	//Set the vehicle to use the automatic gearbox.
	gVehicle.mTransmissionCommandState.targetGear = PxVehicleEngineDriveTransmissionCommandState::eAUTOMATIC_GEAR;

	//Set up the simulation context.
	//The snippet is set up with
	//a) z as the longitudinal axis
	//b) x as the lateral axis
	//c) y as the vertical axis.
	//d) metres  as the lengthscale.
	gVehicleSimulationContext.setToDefault();
	gVehicleSimulationContext.frame.lngAxis = PxVehicleAxes::ePosZ;
	gVehicleSimulationContext.frame.latAxis = PxVehicleAxes::ePosX;
	gVehicleSimulationContext.frame.vrtAxis = PxVehicleAxes::ePosY;
	gVehicleSimulationContext.scale.scale = 1.0f;
	gVehicleSimulationContext.gravity = PxVec3(0.0f, 0.0f, 0.0f);
	gVehicleSimulationContext.physxScene = gScene;
	gVehicleSimulationContext.physxActorUpdateMode = PxVehiclePhysXActorUpdateMode::eAPPLY_ACCELERATION;
	return true;
}

void VehicleObject::cleanupVehicle()
{
	gVehicle.destroy();
}

void VehicleObject::stepPhysics(float timestep)
{
	//Apply the brake, throttle and steer to the command state of the vehicle.
	/*const Command& command = gCommands[gCommandProgress];
	gVehicle.mCommandState.brakes[0] = command.brake;
	gVehicle.mCommandState.nbBrakes = 1;
	gVehicle.mCommandState.throttle = command.throttle;
	gVehicle.mCommandState.steer = command.steer;*/
	gVehicle.mTransmissionCommandState.targetGear = PxVehicleEngineDriveTransmissionCommandState::eAUTOMATIC_GEAR;

	if (GetPressKeyAccel())
		gVehicle.mCommandState.throttle = 1.0f;
	else
		gVehicle.mCommandState.throttle = 0.0f;

	if (GetPressKeyBrake())
		gVehicle.mCommandState.brakes[0] = 1.0f;
	else
		gVehicle.mCommandState.brakes[0] = 0.0f;

	if (GetPressKeyLeft())
		gVehicle.mCommandState.steer = 1.0f;
	else if (GetPressKeyRight())
		gVehicle.mCommandState.steer = -1.0f;
	else
		gVehicle.mCommandState.steer = 0.0f;

	//Forward integrate the vehicle by a single timestep.
	//Apply substepping at low forward speed to improve simulation fidelity.
	const PxVec3 linVel = gVehicle.mPhysXState.physxActor.rigidBody->getLinearVelocity();
	const PxVec3 forwardDir = gVehicle.mPhysXState.physxActor.rigidBody->getGlobalPose().q.getBasisVector2();
	const PxReal forwardSpeed = linVel.dot(forwardDir);
	const PxU8 nbSubsteps = (forwardSpeed < 5.0f ? 3 : 1);
	gVehicle.mComponentSequence.setSubsteps(gVehicle.mComponentSequenceSubstepGroupHandle, nbSubsteps);
	gVehicle.step(timestep, gVehicleSimulationContext);

	//Forward integrate the phsyx scene by a single timestep.
	gScene->simulate(timestep);
	gScene->fetchResults(true);
}

void VehicleObject::Update() {
	transform = gVehicle.mPhysXState.physxActor.rigidBody->getGlobalPose();

	XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
	XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // Idem

	XMMATRIX scale = XMMatrixScaling(0.2f, 0.2f, 0.2f);

	XMMATRIX scaleRotation = XMMatrixMultiply(scale, matRotation);
	XMMATRIX newMatWorld = XMMatrixMultiply(scaleRotation, matTrans);

	mesh->UpdateMatWorld(scale * matRotation * matTrans);
}