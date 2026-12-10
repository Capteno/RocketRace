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
		physics = PhysXManager::GetInstance().GetPhysics();
		scene = PhysXManager::GetInstance().GetScene();

		//PxMaterial* vehicleMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); //décommenter pour encore plus de rebond!
		//vehicleMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
		//material = vehicleMaterial;
		material = PhysXManager::GetInstance().GetMaterial();

		foundation = PhysXManager::GetInstance().GetFoundation();

	}

	Vehicle::Vehicle(std::unique_ptr<Object3D> newMesh) {
		mesh = std::move(newMesh);

		physics = PhysXManager::GetInstance().GetPhysics();
		scene = PhysXManager::GetInstance().GetScene();

		//PxMaterial* vehicleMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); //décommenter pour encore plus de rebond!
		//vehicleMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
		//material = vehicleMaterial;
		material = PhysXManager::GetInstance().GetMaterial();

		foundation = PhysXManager::GetInstance().GetFoundation();

		Init();
	}

	Vehicle::~Vehicle()
	{
		Cleanup();
	}

	void Vehicle::InitMaterialFrictionTable() noexcept
	{
		//Each physx material can be mapped to a tire friction value on a per tire basis.
		//If a material is encountered that is not mapped to a friction value, the friction value used is the specified default value.
		//In this snippet there is only a single material so there can only be a single mapping between material and friction.
		//In this snippet the same mapping is used by all tires.
		physXMaterialFrictions[0].friction = 1.0f;
		physXMaterialFrictions[0].material = material;
		physXDefaultMaterialFriction = 1.0f;
		physXMaterialFrictionCount = 1;
	}

	void Vehicle::UpdateMaterialFrictionTable(bool isOnIce) {

		//isOnIce = !isOnIce;

		if (isOnIce) {
			physXDefaultMaterialFriction = 0.4f;

		}
		else {
			physXDefaultMaterialFriction = 1.0f;
		}

		setPhysXIntegrationParams(vehicle.mBaseParams.axleDescription,
			physXMaterialFrictions, physXMaterialFrictionCount, physXDefaultMaterialFriction,
			vehicle.mPhysXParams);
	}

	bool Vehicle::Init()
	{
		static const EngineDriveVehicle defaultVehicle{};	// ~20 Ko : en static plutôt que temporaire sur la pile (C6262)
		vehicle = defaultVehicle;

		PxInitVehicleExtension(*foundation);

		InitMaterialFrictionTable();

		//Load the params from json or set directly.
		if (!readBaseParamsFromJsonFile(vehicleDataPath.c_str(), "Base.json", vehicle.mBaseParams))
			return false;
		setPhysXIntegrationParams(vehicle.mBaseParams.axleDescription,
			physXMaterialFrictions, physXMaterialFrictionCount, physXDefaultMaterialFriction,
			vehicle.mPhysXParams);
		if (!readEngineDrivetrainParamsFromJsonFile(vehicleDataPath.c_str(), "EngineDrive.json",
			vehicle.mEngineDriveParams))
			return false;

		//Set the states to default.
		if (!vehicle.initialize(*physics, PxCookingParams(PxTolerancesScale()), *material, EngineDriveVehicle::eDIFFTYPE_FOURWHEELDRIVE))
		{
			return false;
		}

		rigidBody = vehicle.mPhysXState.physxActor.rigidBody;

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

		vehicle.setUpActor(*scene, INIT_TRANSFORM_VEHICLE, vehicleName);

		//Set the vehicle in 1st gear.
		vehicle.mEngineDriveState.gearboxState.currentGear = vehicle.mEngineDriveParams.gearBoxParams.neutralGear + 1;
		vehicle.mEngineDriveState.gearboxState.targetGear = vehicle.mEngineDriveParams.gearBoxParams.neutralGear + 1;

		//Set the vehicle to use the automatic gearbox.
		vehicle.mTransmissionCommandState.targetGear = PxVehicleEngineDriveTransmissionCommandState::eAUTOMATIC_GEAR;

		//Set up the simulation context.
		//The snippet is set up with
		//a) z as the longitudinal axis
		//b) x as the lateral axis
		//c) y as the vertical axis.
		//d) metres  as the lengthscale.
		vehicleSimulationContext.setToDefault();
		vehicleSimulationContext.frame.lngAxis = PxVehicleAxes::ePosZ;
		vehicleSimulationContext.frame.latAxis = PxVehicleAxes::ePosX;
		vehicleSimulationContext.frame.vrtAxis = PxVehicleAxes::ePosY;
		vehicleSimulationContext.scale.scale = 1.0f;
		vehicleSimulationContext.gravity = PxVec3(0.0f, 0.0f, 0.0f);
		vehicleSimulationContext.physxScene = scene;
		vehicleSimulationContext.physxActorUpdateMode = PxVehiclePhysXActorUpdateMode::eAPPLY_VELOCITY;

		return true;
	}

	void Vehicle::Cleanup()
	{
		vehicle.destroy();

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
		const PxU8 substepCount = (forwardSpeed < 5.0f ? 6 : 2);
		vehicle.mComponentSequence.setSubsteps(vehicle.mComponentSequenceSubstepGroupHandle, substepCount);
		vehicle.step(timestep, vehicleSimulationContext);
	}

	void Vehicle::Update() {
		PxTransform transform = rigidBody->getGlobalPose();

		XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
		XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // Conversion main droite à main gauche

		mesh->UpdateMatRotationTranslation(matRotation, matTrans);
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
		if (isAccelKeyPressed) {
			vehicle.mTransmissionCommandState.targetGear = PxVehicleEngineDriveTransmissionCommandState::eAUTOMATIC_GEAR;
			vehicle.mCommandState.throttle = 1.0f;
		}
		else if (isBrakeKeyPressed) {
			vehicle.mTransmissionCommandState.targetGear = PxVehicleDirectDriveTransmissionCommandState::eREVERSE;
			vehicle.mCommandState.throttle = 1.0f;
			PostFXManager::GetInstance().GetBloomPostFX().get()->SetBloomIntensityRL(2.0);
		}
		else {
			vehicle.mCommandState.throttle = 0.0f;
			PostFXManager::GetInstance().GetBloomPostFX().get()->SetBloomIntensityRL(1.0);
		}

		if (isLeftKeyPressed)
			vehicle.mCommandState.steer = 1.0f;
		else if (isRightKeyPressed)
			vehicle.mCommandState.steer = -1.0f;
		else
			vehicle.mCommandState.steer = 0.0f;
	}
} // namespace RocketRace
