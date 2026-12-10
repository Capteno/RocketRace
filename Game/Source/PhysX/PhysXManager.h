#pragma once

#include "GameObject/ObjectType.h"
#include "GameObject/PhysicsBody.h"
#include "PhysX/ContactListener.h"
#include "Resources/OBJLoader.h"
#include "Utils/Singleton.h"

#include <PxPhysicsAPI.h>
#include <snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h>
#include <snippetvehicle2common/serialization/BaseSerialization.h>
#include <snippetvehicle2common/serialization/EngineDrivetrainSerialization.h>

#include <memory>
#include <string>

namespace RocketRace
{
	class PhysXManager : public Singleton<PhysXManager> {
	private:
		// Si l'on enlève inline static il y aura un bug lors du clean up
		physx::PxDefaultAllocator			pxAllocator;
		physx::PxDefaultErrorCallback		pxErrorCallback;
		physx::PxFoundation*				pxFoundation = NULL;
		physx::PxPhysics*					pxPhysics = NULL;
		physx::PxDefaultCpuDispatcher*	pxDispatcher = NULL;
		physx::PxScene*					pxScene = NULL;
		physx::PxMaterial*				pxMaterial = NULL;
		physx::PxPvd*						pxPvd = NULL;

		std::unique_ptr<ContactListener> contactListener = std::make_unique<ContactListener>();

		bool isPhysXDisabled = false;

	public:
		void SetPhysXDisabled(bool value) noexcept { isPhysXDisabled = value; }
		bool IsPhysXDisabled() const noexcept { return isPhysXDisabled; }

		~PhysXManager();

		// Méthodes de gestion de la physique
		void InitPhysics();
		void StepPhysics();

		// Getters objets PhysX
		physx::PxDefaultAllocator      GetDefaultAllocator() noexcept      { return pxAllocator; }
		physx::PxDefaultErrorCallback  GetDefaultErrorCallback() noexcept   { return pxErrorCallback; }
		physx::PxFoundation*           GetFoundation() noexcept            { return pxFoundation; }
		physx::PxPhysics*              GetPhysics() noexcept               { return pxPhysics; }
		physx::PxDefaultCpuDispatcher* GetDefaultCpuDispatcher() noexcept  { return pxDispatcher; }
		physx::PxScene*                GetScene() noexcept                 { return pxScene; }
		physx::PxMaterial*             GetMaterial() noexcept              { return pxMaterial; }
		physx::PxPvd*                  GetPvd() noexcept                   { return pxPvd; }

		ContactListener* GetContactListener() noexcept { return contactListener.get(); }

		// ==================================================================================================================================================== //
		// ======================================================================== UTILS ===================================================================== //
		// ==================================================================================================================================================== //

		bool IsActorInAreaVehicle(physx::PxRigidActor* actor) const;
		physx::PxQuat GetQuaternionWithPos(physx::PxVec3 centerToPosOBJ);
		physx::PxVec3 GetVecCenterPosOBJWithBlenderQuat(physx::PxQuat quatBlender);

		PhysicsBody CreateBoxRigidDynamic(physx::PxTransform transform, physx::PxVec3 size, float density, ObjectType objectType);
		PhysicsBody  CreateBoxRigidStatic(physx::PxTransform transform, physx::PxVec3 size, bool isTrigger, ObjectType objectType);

		PhysicsBody CreateSphereRigidDynamic(physx::PxTransform transform, float radius, ObjectType objectType);
		PhysicsBody  CreateSphereRigidStatic(physx::PxTransform transform, float radius, ObjectType objectType);

		PhysicsBody CreateDynamicWithCooking(physx::PxTransform transform, std::string fileName, std::string filePath, ObjectType objectType);
		PhysicsBody  CreateStaticWithCooking(physx::PxTransform transform, std::string fileName, std::string filePath, float diffScale, bool isSceneQueryNeeded, ObjectType objectType);

		PhysicsBody CreateStaticHullWithCooking(physx::PxTransform transform, std::string fileName, std::string filePath, bool isSceneQueryNeeded, ObjectType objectType);

	private:
		// Mesh de collision cuisiné depuis un OBJ de Data/, relu depuis le cache utilisateur s'il est à jour
		physx::PxTriangleMesh* CookedTriangleMesh(const std::string& fileName, const std::string& filePath);
		physx::PxConvexMesh*   CookedConvexMesh(const std::string& fileName, const std::string& filePath);
	};
} // namespace RocketRace
