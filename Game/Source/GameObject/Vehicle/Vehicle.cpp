#include "stdafx.h"
#include "GameObject/Vehicle/Vehicle.h"

#include "Audio/AudioManager.h"
#include "GameObject/ObjectType.h"
#include "MeshObject/Drawable.h"
#include "PhysX/PhysXManager.h"
#include "Render/PostFX/PostFXManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <stdexcept>

using namespace DirectX;
using namespace physx;
using namespace physx::vehicle2;
using namespace snippetvehicle2;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	Vehicle::Vehicle()
	{
		physics = PhysXManager::GetInstance().GetPhysics();
		scene = PhysXManager::GetInstance().GetScene();
		material = PhysXManager::GetInstance().GetMaterial();
		foundation = PhysXManager::GetInstance().GetFoundation();
	}

	Vehicle::Vehicle(std::unique_ptr<Drawable> newDrawable)
	{
		drawable = std::move(newDrawable);

		physics = PhysXManager::GetInstance().GetPhysics();
		scene = PhysXManager::GetInstance().GetScene();
		material = PhysXManager::GetInstance().GetMaterial();
		foundation = PhysXManager::GetInstance().GetFoundation();

		Init();
	}

	Vehicle::~Vehicle()
	{
		Cleanup();
	}

	void Vehicle::Init()
	{
		static const EngineDriveVehicle defaultVehicle{};	// ~20 Ko : en static plutôt que temporaire sur la pile (C6262)
		vehicle = defaultVehicle;

		PxInitVehicleExtension(*foundation);

		InitMaterialFrictionTable();

		// ===== Paramètres (json) =====
		if (!readBaseParamsFromJsonFile(vehicleDataPath.c_str(), "Base.json", vehicle.mBaseParams)) {
			throw std::runtime_error("Lecture impossible : " + vehicleDataPath + "/Base.json");
		}

		setPhysXIntegrationParams(vehicle.mBaseParams.axleDescription, physXMaterialFrictions, physXMaterialFrictionCount, physXDefaultMaterialFriction, vehicle.mPhysXParams);

		if (!readEngineDrivetrainParamsFromJsonFile(vehicleDataPath.c_str(), "EngineDrive.json", vehicle.mEngineDriveParams)) {
			throw std::runtime_error("Lecture impossible : " + vehicleDataPath + "/EngineDrive.json");
		}

		// ===== États par défaut =====
		if (!vehicle.initialize(*physics, PxCookingParams(PxTolerancesScale()), *material, EngineDriveVehicle::eDIFFTYPE_FOURWHEELDRIVE))
		{
			throw std::runtime_error("Initialisation PhysX du vehicule impossible");
		}

		rigidBody = vehicle.mPhysXState.physxActor.rigidBody;

		// ===== Forme de collision =====
		for (PxU32 i = 0; i < 1; i++) // il faut laisser 1 pour le véhicule
		{
			PxFilterData vehicleFilterData;
			vehicleFilterData.word0 = ToIndex(ObjectType::Vehicle);
			PxShape* shape = nullptr;
			rigidBody->getShapes(&shape, 1, i);

			shape->setGeometry(PxBoxGeometry(0.841f/0.9f, 0.9f, 2.55f/1.3f));	// dimensions par défaut : 0.841, 0.655, 2.470

			shape->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE, true);
			shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
			shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, false);
			shape->setSimulationFilterData(vehicleFilterData);
		}

		vehicle.setUpActor(*scene, INIT_TRANSFORM_VEHICLE, vehicleName);

		// ===== Boîte de vitesses : 1re vitesse, mode automatique =====
		vehicle.mEngineDriveState.gearboxState.currentGear = vehicle.mEngineDriveParams.gearBoxParams.neutralGear + 1;
		vehicle.mEngineDriveState.gearboxState.targetGear = vehicle.mEngineDriveParams.gearBoxParams.neutralGear + 1;
		vehicle.mTransmissionCommandState.targetGear = PxVehicleEngineDriveTransmissionCommandState::eAUTOMATIC_GEAR;

		// ===== Contexte de simulation =====
		// Axes : z longitudinal, x latéral, y vertical ; unité : mètre.
		// Gravité nulle : elle est appliquée vers le centre de la planète par SimulateGravity.
		vehicleSimulationContext.setToDefault();
		vehicleSimulationContext.frame.lngAxis = PxVehicleAxes::ePosZ;
		vehicleSimulationContext.frame.latAxis = PxVehicleAxes::ePosX;
		vehicleSimulationContext.frame.vrtAxis = PxVehicleAxes::ePosY;
		vehicleSimulationContext.scale.scale = 1.0f;
		vehicleSimulationContext.gravity = PxVec3(0.0f, 0.0f, 0.0f);
		vehicleSimulationContext.physxScene = scene;
		vehicleSimulationContext.physxActorUpdateMode = PxVehiclePhysXActorUpdateMode::eAPPLY_VELOCITY;
	}

	void Vehicle::StepPhysics(float timestep)
	{
		linearVelocity = rigidBody->getLinearVelocity();
		angularVelocity = rigidBody->getAngularVelocity();
		forwardVector = rigidBody->getGlobalPose().q.getBasisVector2();
		speed = linearVelocity.magnitude();
		forwardSpeed = linearVelocity.dot(forwardVector);

		constexpr int boostMaxSpeeds[BOOST_TIER_COUNT] = { 35, 60, 100 };
		for (size_t tier = 0; tier < BOOST_TIER_COUNT; ++tier) {
			if (pendingBoosts[tier]) {
				Boost(boostMaxSpeeds[tier]);
				pendingBoosts[tier] = false;
			}
		}

		HandleInput();

		// Sous-pas plus nombreux à basse vitesse pour une simulation plus fidèle
		const PxU8 substepCount = (forwardSpeed < 5.0f ? 6 : 2);
		vehicle.mComponentSequence.setSubsteps(vehicle.mComponentSequenceSubstepGroupHandle, substepCount);
		vehicle.step(timestep, vehicleSimulationContext);
	}

	void Vehicle::Update()
	{
		PxTransform transform = rigidBody->getGlobalPose();

		XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // DirectX est main gauche et PhysX main droite
		XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // conversion main droite vers main gauche

		drawable->UpdateMatRotationTranslation(matRotation, matTrans);
	}

	void Vehicle::Cleanup()
	{
		vehicle.destroy();

		PxCloseVehicleExtension();
	}

	void Vehicle::SimulateGravity()
	{
		const PxVec3 vecOriginToObject = (INIT_TRANSFORM_PLANET.p - rigidBody->getGlobalPose().p);

		const float norm = MASS_GRAVITY_CENTER * rigidBody->getMass() * GRAVITY_VALUE;
		const auto gravityForce = vecOriginToObject.getNormalized() * norm / (RADIUS_PLANET * RADIUS_PLANET);
		rigidBody->addForce(gravityForce);
	}

	// ==================================================================================================================================================== //
	// ===================================================================== FRICTION ===================================================================== //
	// ==================================================================================================================================================== //

	void Vehicle::InitMaterialFrictionTable() noexcept
	{
		// Un seul matériau : une seule correspondance matériau/friction, partagée par tous les pneus.
		// Un matériau sans correspondance utilise la friction par défaut.
		physXMaterialFrictions[0].friction = DEFAULT_FRICTION;
		physXMaterialFrictions[0].material = material;
		physXDefaultMaterialFriction = DEFAULT_FRICTION;
		physXMaterialFrictionCount = 1;
	}

	void Vehicle::UpdateMaterialFrictionTable(bool isOnIce)
	{
		physXDefaultMaterialFriction = isOnIce ? ICE_FRICTION : DEFAULT_FRICTION;

		setPhysXIntegrationParams(vehicle.mBaseParams.axleDescription, physXMaterialFrictions, physXMaterialFrictionCount, physXDefaultMaterialFriction, vehicle.mPhysXParams);
	}

	// ==================================================================================================================================================== //
	// ================================================================ UTILITAIRES PRIVÉS ================================================================ //
	// ==================================================================================================================================================== //

	void Vehicle::Boost(int maxSpeed)
	{
		rigidBody->addForce(forwardVector * (4'000 + (maxSpeed - speed) / maxSpeed * 60'000), PxForceMode::eIMPULSE, true);
		AudioManager::GetInstance().PlayLoadedEvent("event:/ContactSounds/Boost");
	}

	void Vehicle::HandleInput() noexcept
	{
		if (isAccelKeyPressed) {
			vehicle.mTransmissionCommandState.targetGear = PxVehicleEngineDriveTransmissionCommandState::eAUTOMATIC_GEAR;
			vehicle.mCommandState.throttle = 1.0f;
		}
		else if (isBrakeKeyPressed) {
			vehicle.mTransmissionCommandState.targetGear = PxVehicleDirectDriveTransmissionCommandState::eREVERSE;
			vehicle.mCommandState.throttle = 1.0f;
			PostFXManager::GetInstance().GetBloom().SetBloomIntensityRL(2.0);
		}
		else {
			vehicle.mCommandState.throttle = 0.0f;
			PostFXManager::GetInstance().GetBloom().SetBloomIntensityRL(1.0);
		}

		if (isLeftKeyPressed) {
			vehicle.mCommandState.steer = 1.0f;
		}
		else if (isRightKeyPressed) {
			vehicle.mCommandState.steer = -1.0f;
		}
		else {
			vehicle.mCommandState.steer = 0.0f;
		}
	}
} // namespace RocketRace
