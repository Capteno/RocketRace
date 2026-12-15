#pragma once

#include "Gameplay/BoostTier.h"
#include "MeshObject/Drawable.h"
#include "Utils/Paths.h"

#include <PxPhysicsAPI.h>
#include <snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h>
#include <snippetvehicle2common/physxintegration/PhysXIntegration.h>

#include <array>
#include <cmath>
#include <memory>
#include <string>

namespace RocketRace
{
	class Vehicle
	{
	private:
		std::unique_ptr<Drawable> drawable;

		// Objets PhysX partagés (fournis par PhysXManager) et acteur du véhicule
		physx::PxPhysics* physics = nullptr;
		physx::PxScene* scene = nullptr;
		physx::PxMaterial* material = nullptr;
		physx::PxFoundation* foundation = nullptr;
		physx::PxRigidBody* rigidBody = nullptr;

		// Véhicule PhysX à transmission moteur
		snippetvehicle2::EngineDriveVehicle vehicle;

		// Paramètres globaux de la simulation (axes, échelle, gravité)
		physx::vehicle2::PxVehiclePhysXSimulationContext vehicleSimulationContext;

		// Dossier des fichiers json du véhicule
		const std::string vehicleDataPath = DataPath("Models/Global/vehicledata");

		// Correspondance entre PxMaterial et friction des pneus
		physx::vehicle2::PxVehiclePhysXMaterialFriction physXMaterialFrictions[16]{};
		physx::PxU32 physXMaterialFrictionCount = 0;
		physx::PxReal physXDefaultMaterialFriction = 1.0f;

		// Nom du véhicule dans PVD
		const char* vehicleName = "engineDrive";

		// Cinématique, mise à jour à chaque StepPhysics
		physx::PxVec3 linearVelocity = physx::PxVec3(0.0f, 0.0f, 0.0f);
		physx::PxVec3 angularVelocity = physx::PxVec3(0.0f, 0.0f, 0.0f);
		physx::PxVec3 forwardVector = physx::PxVec3(0.0f, 0.0f, 1.0f);
		float speed = 0.0f;
		float forwardSpeed = 0.0f;

		// Entrées
		bool isAccelKeyPressed = false;
		bool isBrakeKeyPressed = false;
		bool isLeftKeyPressed = false;
		bool isRightKeyPressed = false;

		// États de jeu
		int level = 1;
		bool isInTunnel = false;
		std::array<bool, BOOST_TIER_COUNT> pendingBoosts = {};

		void Boost(int maxSpeed);
		void HandleInput() noexcept;

	public:
		// ===== Cycle de vie =====
		Vehicle();
		Vehicle(std::unique_ptr<Drawable> newDrawable);
		~Vehicle();

		void Init();	// lève std::runtime_error si les paramètres du véhicule ne peuvent pas être chargés
		void StepPhysics(float timestep);
		void Update();
		void Cleanup();
		void SimulateGravity();

		// ===== Friction =====
		void InitMaterialFrictionTable() noexcept;
		void UpdateMaterialFrictionTable(bool isOnIce);

		// ===== Accesseurs =====
		Drawable* GetDrawable() noexcept { return drawable.get(); }
		physx::PxRigidBody* GetRigidDynamic() noexcept { return rigidBody; }
		snippetvehicle2::EngineDriveVehicle* GetVehiclePX() noexcept { return &vehicle; }
		physx::PxVec3 GetPosition() { return rigidBody->getGlobalPose().p; }
		physx::PxQuat GetRotation() { return rigidBody->getGlobalPose().q; }
		float GetAngle() { return atan2(rigidBody->getGlobalPose().p.y, rigidBody->getGlobalPose().p.z); }
		physx::PxReal GetDefaultMaterialFriction() const noexcept { return physXDefaultMaterialFriction; }
		float GetCurrentSpeed() const noexcept { return speed; }

		// ===== Entrées =====
		void SetAccelKeyPressed(bool value) noexcept { isAccelKeyPressed = value; }
		void SetBrakeKeyPressed(bool value) noexcept { isBrakeKeyPressed = value; }
		void SetLeftKeyPressed(bool value) noexcept { isLeftKeyPressed = value; }
		void SetRightKeyPressed(bool value) noexcept { isRightKeyPressed = value; }

		// ===== Boost =====
		void TakeBoost(BoostTier tier) noexcept { pendingBoosts[ToIndex(tier)] = true; }	// appliqué au prochain StepPhysics

		// ===== Tunnel =====
		bool IsInTunnel() const noexcept { return isInTunnel; }
		void SetInTunnel(const bool value) noexcept { isInTunnel = value; }

		// ===== Niveau =====
		int GetLevel() const noexcept { return level; }
		void LevelUp() noexcept { level++; }
		void RestartLevel() noexcept { level = 1; }
	};
} // namespace RocketRace
