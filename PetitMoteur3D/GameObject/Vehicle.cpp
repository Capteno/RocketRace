#include "stdafx.h"
#include "fstream"

#include "Vehicle.h"

#include "../PhysXManager.h"
#include "../RenderManager.h"
#include "../VehicleManager.h"
#include "../AudioManager.h"
#include "TypeObject.h"
#include "../Constantes.h"

#include "../../physx/snippets/snippetvehicle2common/physxintegration/PhysXIntegration.h"

using namespace physx;
using namespace physx::vehicle2;
using namespace snippetvehicle2;

Vehicle::Vehicle()
{
	gPhysics = PhysXManager::GetInstance().GetPhysics();
	gScene = PhysXManager::GetInstance().GetScene();
	
	//PxMaterial* vehicleMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); //décommenter pour encore plus de rebond!
	//vehicleMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
	//gMaterial = vehicleMaterial;
	gMaterial = PhysXManager::GetInstance().GetMaterial();
	
	gFoundation = PhysXManager::GetInstance().GetFoundation();
	
}

Vehicle::Vehicle(std::unique_ptr<Objet3D> _mesh) {
	SetMesh(std::move(_mesh));

	gPhysics = PhysXManager::GetInstance().GetPhysics();
	gScene = PhysXManager::GetInstance().GetScene();
	
	//PxMaterial* vehicleMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); //décommenter pour encore plus de rebond!
	//vehicleMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
	//gMaterial = vehicleMaterial;
	gMaterial = PhysXManager::GetInstance().GetMaterial();
	
	gFoundation = PhysXManager::GetInstance().GetFoundation();

	initVehicle();

	rigidDynamic = gVehicle.mPhysXState.physxActor.rigidBody;
}

Vehicle::~Vehicle() = default;

void Vehicle::Update(float deltaTime)
{
}

void Vehicle::initMaterialFrictionTable()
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

void Vehicle::SetMaterialFrictionTable(bool isOnIce) {
	if (isOnIce) {
		gVehicle.mPhysXParams.physxMaterialFrictionParams->defaultFriction = 0.5f;

		//gVehicle.mPhysXState.create(gVehicle.mBaseParams, gVehicle.mPhysXParams, *PhysXManager::GetInstance().GetPhysics(), PxCookingParams(PxTolerancesScale()), *PhysXManager::GetInstance().GetMaterial());
		//gPhysXMaterialFrictions[0].friction = 0.1f;
	}
	else {
		gVehicle.mPhysXParams.physxMaterialFrictionParams->defaultFriction = 1.0f;
		//gVehicle.mPhysXState.create(gVehicle.mBaseParams, gVehicle.mPhysXParams, *PhysXManager::GetInstance().GetPhysics(), PxCookingParams(PxTolerancesScale()), *PhysXManager::GetInstance().GetMaterial());
		//gPhysXMaterialFrictions[0].friction = gPhysXDefaultMaterialFriction;
	}
	return;
}

bool Vehicle::initVehicle()
{
	gVehicle = EngineDriveVehicle();

	PxInitVehicleExtension(*gFoundation);

	initMaterialFrictionTable();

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

	for (PxU32 i = 0; i < 1; i++) // il faut laisser 1 pour le vehicule
	{
		PxFilterData vehiculeFilterData;
		vehiculeFilterData.word0 = STypeObject::eVehicule;
		//vehiculeFilterData.word1 = STypeObject::eHardObject;
		PxShape* shape = NULL;
		gVehicle.mPhysXState.physxActor.rigidBody->getShapes(&shape, 1, i);

		shape->setGeometry(PxBoxGeometry(0.841f/0.9f, 0.9f, 2.55f/1.3f));
		// 0.841, 0.655, 2.470 - Dimensions par défaut

		shape->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE, true);
		shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
		shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, false);
		shape->setSimulationFilterData(vehiculeFilterData);
	}

	gVehicle.setUpActor(*gScene, INIT_TRANSFORM_VEHICLE, gVehicleName);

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
	gVehicleSimulationContext.physxActorUpdateMode = PxVehiclePhysXActorUpdateMode::eAPPLY_VELOCITY;

	return true;
}

void Vehicle::cleanupVehicle()
{
	gVehicle.destroy();

	PxCloseVehicleExtension();
}

void Vehicle::stepPhysics(float timestep)
{
	if (VehicleManager::GetInstance().IsTakingBoost()) {
		PxVec3 forward = rigidDynamic->getGlobalPose().q.getBasisVector2().getNormalized();
		float speed = rigidDynamic->getLinearVelocity().magnitude();
		
		rigidDynamic->addForce(forward * (4'000+(40 - speed) / 40 *60'000), PxForceMode::eIMPULSE, true);
		AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Boost");

		VehicleManager::GetInstance().SetIsTakingBoost(false);
	}

	if (VehicleManager::GetInstance().IsOnIce()) {
		VehicleManager::GetInstance().GetVehicle()->SetMaterialFrictionTable(true);
	}
	else {
		VehicleManager::GetInstance().GetVehicle()->SetMaterialFrictionTable(false);
	}

	//Apply the brake, throttle and steer to the command state of the vehicle.
	if (GetPressKeyAccel()) {
		gVehicle.mTransmissionCommandState.targetGear = PxVehicleEngineDriveTransmissionCommandState::eAUTOMATIC_GEAR;
		gVehicle.mCommandState.throttle = 1.0f;
	}
	else if (GetPressKeyBrake()) {
		gVehicle.mTransmissionCommandState.targetGear = PxVehicleDirectDriveTransmissionCommandState::eREVERSE;
		gVehicle.mCommandState.throttle = 1.0f;
	}
	else
		gVehicle.mCommandState.throttle = 0.0f;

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

float Vehicle::GetCurrentSpeed() {
	const PxVec3 linVel = gVehicle.mPhysXState.physxActor.rigidBody->getLinearVelocity();
	const PxVec3 forwardDir = gVehicle.mPhysXState.physxActor.rigidBody->getGlobalPose().q.getBasisVector2();
	float linVelMagnitude = linVel.magnitude();
	return linVelMagnitude;
}

void Vehicle::Update() {
	PxTransform transform = gVehicle.mPhysXState.physxActor.rigidBody->getGlobalPose();

	XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
	XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // Conversion main droite à main gauche

	mesh->UpdateMatTranslation(matTrans);
	mesh->UpdateMatRotation(matRotation);
}