#pragma once

#include "GameObject/TypeObject.h"
#include "PhysX/HandleContact.h"
#include "Ressource/ChargeurOBJ.h"

#include <PxPhysicsAPI.h>
#include <snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h>
#include <snippetvehicle2common/serialization/BaseSerialization.h>
#include <snippetvehicle2common/serialization/EngineDrivetrainSerialization.h>

#include <memory>
#include <string>

namespace PM3D
{
    class PhysXManager {
    private:
        PhysXManager() = default;
        ~PhysXManager();

        PhysXManager(const PhysXManager&) = delete;
        PhysXManager& operator=(const PhysXManager&) = delete;

        // Si l'on enlève inline static il y aura un bug lors du clean up
        inline static physx::PxDefaultAllocator		pxAllocator;
        inline static physx::PxDefaultErrorCallback	pxErrorCallback;
        inline static physx::PxFoundation*             pxFoundation = NULL;
        inline static physx::PxPhysics*                pxPhysics = NULL;
        inline static physx::PxDefaultCpuDispatcher*   pxDispatcher = NULL;
        inline static physx::PxScene*                  pxScene = NULL;
        inline static physx::PxMaterial*               pxMaterial = NULL;
        inline static physx::PxPvd*                    pxPvd = NULL;

        std::unique_ptr<HandleContact> myCallback = std::make_unique<HandleContact>();

    	bool PhysXDisabled = false;

    public:
        static PhysXManager& GetInstance() {
            static PhysXManager instance;
            return instance;
        }

    	void SetPhysXDiabled(bool disabled) noexcept { PhysXDisabled = disabled; }
    	bool GetPhysXDisabled() const noexcept { return PhysXDisabled; }

        // Méthodes de gestion de la physique
        void InitPhysics(bool interactive);
        void StepPhysics(bool interactive);
        void CleanupPhysics(bool interactive);

        // Getters objets PhysX
        physx::PxDefaultAllocator      GetDefaultAllocator() noexcept      { return pxAllocator; }
        physx::PxDefaultErrorCallback  GeDefaultErrorCallback() noexcept   { return pxErrorCallback; }
        physx::PxFoundation*           GetFoundation() noexcept            { return pxFoundation; }
        physx::PxPhysics*              GetPhysics() noexcept               { return pxPhysics; }
        physx::PxDefaultCpuDispatcher* GetDefaultCpuDispatcher() noexcept  { return pxDispatcher; }
        physx::PxScene*                GetScene() noexcept                 { return pxScene; }
        physx::PxMaterial*             GetMaterial() noexcept              { return pxMaterial; }
        physx::PxPvd*                  GetPvd() noexcept                   { return pxPvd; }

    	HandleContact* GetHandleContact() noexcept { return myCallback.get(); }

        // ==================================================================================================================================================== //
        // ======================================================================== UTILS ===================================================================== //
        // ==================================================================================================================================================== //

        bool isActorInAreaVehicule(physx::PxRigidActor* actor) const;
        physx::PxQuat GetQuaternionWithPos(physx::PxVec3 centerToPosOBJ);
        physx::PxVec3 GetVecCenterPosOBJWithBlenderQuat(physx::PxQuat quatBlender);

        physx::PxRigidDynamic* CreateBoxRigidDynamic(physx::PxTransform transform, physx::PxVec3 size, float density, STypeObject::Enum typeObject);
        physx::PxRigidStatic*  CreateBoxRigidStatic(physx::PxTransform transform, physx::PxVec3 size, bool isTrigger, STypeObject::Enum typeObject);

        physx::PxRigidDynamic* CreateSphereRigidDynamic(physx::PxTransform transform, float radius, STypeObject::Enum typeObject);
        physx::PxRigidStatic*  CreateSphereRigidStatic(physx::PxTransform transform, float radius, STypeObject::Enum typeObject);

        physx::PxRigidDynamic* CreateDynamicWithCooking(physx::PxTransform transform, std::string fileName, std::string filePath, STypeObject::Enum typeObject);
        physx::PxRigidStatic*  CreateStaticWithCooking(physx::PxTransform transform, std::string fileName, std::string filePath, float diffScale, bool isSceneQueryNeeded, STypeObject::Enum typeObject);

        physx::PxTriangleMesh* CookMeshToShape(ChargeurOBJ chargeur, const std::string& savePath);
        physx::PxTriangleMesh* LoadCookedMesh(std::string& savePath);

        physx::PxRigidStatic* CreateStaticHullWithCooking(physx::PxTransform transform, std::string fileName, std::string filePath, bool isSceneQueryNeeded, STypeObject::Enum typeObject);
        physx::PxConvexMesh*  CookHullToShape(ChargeurOBJ chargeur, const std::string& savePath);
        physx::PxConvexMesh*  LoadCookedHull(std::string& savePath);
    };
} // namespace PM3D
