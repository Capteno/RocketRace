#include "stdafx.h"
#include "GameObject/Vehicle/Vehicle.h"

#include "Audio/AudioManager.h"
#include "Effects/PostFX/PostFXManager.h"
#include "GameObject/ObjectType.h"
#include "MeshObject/Object3D.h"
#include "PhysX/PhysXManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;
using namespace physx::vehicle2;
using namespace snippetvehicle2;

namespace RocketRace
{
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

	Vehicle::Vehicle(std::unique_ptr<Object3D> _mesh) {
		SetMesh(std::move(_mesh));

		gPhysics = PhysXManager::GetInstance().GetPhysics();
		gScene = PhysXManager::GetInstance().GetScene();

		//PxMaterial* vehicleMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); //décommenter pour encore plus de rebond!
		//vehicleMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
		//gMaterial = vehicleMaterial;
		gMaterial = PhysXManager::GetInstance().GetMaterial();

		gFoundation = PhysXManager::GetInstance().GetFoundation();

		Init();
	}

	Vehicle::~Vehicle()
	{
		Cleanup();
	}

	void Vehicle::initMaterialFrictionTable() noexcept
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

	void Vehicle::UpdateMaterialFrictionTable(bool isOnIce) {

		//isOnIce = !isOnIce;

		if (isOnIce) {
			gPhysXDefaultMaterialFriction = 0.4f;

		}
		else {
			gPhysXDefaultMaterialFriction = 1.0f;
		}

		setPhysXIntegrationParams(gVehicle.mBaseParams.axleDescription,
			gPhysXMaterialFrictions, gNbPhysXMaterialFrictions, gPhysXDefaultMaterialFriction,
			gVehicle.mPhysXParams);
	}

	bool Vehicle::Init()
	{
		static const EngineDriveVehicle defaultVehicle{};	// ~20 Ko : en static plutôt que temporaire sur la pile (C6262)
		gVehicle = defaultVehicle;

		PxInitVehicleExtension(*gFoundation);

		initMaterialFrictionTable();

		//Load the params from json or set directly.
		if (!readBaseParamsFromJsonFile(gVehicleDataPath.c_str(), "Base.json", gVehicle.mBaseParams))
			return false;
		setPhysXIntegrationParams(gVehicle.mBaseParams.axleDescription,
			gPhysXMaterialFrictions, gNbPhysXMaterialFrictions, gPhysXDefaultMaterialFriction,
			gVehicle.mPhysXParams);
		if (!readEngineDrivetrainParamsFromJsonFile(gVehicleDataPath.c_str(), "EngineDrive.json",
			gVehicle.mEngineDriveParams))
			return false;

		//Set the states to default.
		if (!gVehicle.initialize(*gPhysics, PxCookingParams(PxTolerancesScale()), *gMaterial, EngineDriveVehicle::eDIFFTYPE_FOURWHEELDRIVE))
		{
			return false;
		}

		rigidBody = gVehicle.mPhysXState.physxActor.rigidBody;

		for (PxU32 i = 0; i < 1; i++) // il faut laisser 1 pour le vehicule
		{
			PxFilterData vehicleFilterData;
			vehicleFilterData.word0 = ToIndex(ObjectType::Vehicle);
			//vehicleFilterData.word1 = ObjectType::HardObject;
			PxShape* shape = NULL;
			rigidBody->getShapes(&shape, 1, i);

			shape->setGeometry(PxBoxGeometry(0.841f/0.9f, 0.9f, 2.55f/1.3f));
			// 0.841, 0.655, 2.470 - Dimensions par défaut

			shape->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE, true);
			shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
			shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, false);
			shape->setSimulationFilterData(vehicleFilterData);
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

	void Vehicle::Cleanup()
	{
		gVehicle.destroy();

		PxCloseVehicleExtension();
	}

	void Vehicle::StepPhysics(float timestep)
	{
		linearVelocity		= rigidBody->getLinearVelocity();
		angularVelocity		= rigidBody->getAngularVelocity();
		forwardVector		= rigidBody->getGlobalPose().q.getBasisVector2();
		speed				= linearVelocity.magnitude();
		forwardSpeed		= linearVelocity.dot(forwardVector);

		if (isTakingBoost) {
			Boost(35);
			isTakingBoost = false;
		}

		if (isTakingSuperBoost) {
			Boost(60);
			isTakingSuperBoost = false;
		}
		if (isTakingSuperSuperBoost) {
			Boost(100);
			isTakingSuperSuperBoost = false;
		}

		if (false)
			UpdateMaterialFrictionTable(false);

		//Apply the brake, throttle and steer to the command state of the vehicle.
		HandleInput();

		//Forward integrate the vehicle by a single timestep.
		//Apply substepping at low forward speed to improve simulation fidelity.
		const PxU8 nbSubsteps = (forwardSpeed < 5.0f ? 6 : 2);
		gVehicle.mComponentSequence.setSubsteps(gVehicle.mComponentSequenceSubstepGroupHandle, nbSubsteps);
		gVehicle.step(timestep, gVehicleSimulationContext);
	}

	void Vehicle::Update() {
		PxTransform transform = rigidBody->getGlobalPose();

		XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
		XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // Conversion main droite à main gauche

		mesh->UpdateMatTranslation(matTrans);
		mesh->UpdateMatRotation(matRotation);
	}

	void Vehicle::SimulateGravity() {
		const PxVec3 vecOriginToObject = (INIT_TRANSFORM_PLANET.p - rigidBody->getGlobalPose().p);

		const float norm = MASS_GRAVITY_CENTER * rigidBody->getMass() * GRAVITY_VALUE;
		const auto gravityForce = vecOriginToObject.getNormalized() * norm / (RADIUS_PLANET * RADIUS_PLANET);
		rigidBody->addForce(gravityForce);
	}

	void Vehicle::Boost(int maxSpeed) {
		rigidBody->addForce(forwardVector * (4'000 + (maxSpeed - speed) / maxSpeed * 60'000), PxForceMode::eIMPULSE, true);
		AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Boost");
	}

	void Vehicle::HandleInput() noexcept {
		if (pressKeyAccel) {
			gVehicle.mTransmissionCommandState.targetGear = PxVehicleEngineDriveTransmissionCommandState::eAUTOMATIC_GEAR;
			gVehicle.mCommandState.throttle = 1.0f;
		}
		else if (pressKeyBrake) {
			gVehicle.mTransmissionCommandState.targetGear = PxVehicleDirectDriveTransmissionCommandState::eREVERSE;
			gVehicle.mCommandState.throttle = 1.0f;
			PostFXManager::GetInstance().GetBloomPostFX().get()->SetBloomIntensityRL(2.0);
		}
		else {
			gVehicle.mCommandState.throttle = 0.0f;
			PostFXManager::GetInstance().GetBloomPostFX().get()->SetBloomIntensityRL(1.0);
		}

		if (pressKeyLeft)
			gVehicle.mCommandState.steer = 1.0f;
		else if (pressKeyRight)
			gVehicle.mCommandState.steer = -1.0f;
		else
			gVehicle.mCommandState.steer = 0.0f;
	}
} // namespace RocketRace
