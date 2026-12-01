#pragma once

#include <vector>
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/PhysXDynamicObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/Vehicle/Vehicle.h"
#include "Ressource/ChargeurOBJ.h" 
#include "PhysX/HandleContact.h" 
#include "GameObject/TypeObject.h" 

#include "PxPhysicsAPI.h"

#include "snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h"
#include "snippetvehicle2common/serialization/BaseSerialization.h"
#include "snippetvehicle2common/serialization/EngineDrivetrainSerialization.h"

using namespace physx;
using namespace physx::vehicle2;
using namespace snippetvehicle2;


class PhysXManager {
private:
    PhysXManager() = default;
    ~PhysXManager();

    PhysXManager(const PhysXManager&) = delete;
    PhysXManager& operator=(const PhysXManager&) = delete;

    // Si l'on enlève inline static il y aura un bug lors du clean up
    inline static PxDefaultAllocator		pxAllocator;
    inline static PxDefaultErrorCallback	pxErrorCallback;
    inline static PxFoundation*             pxFoundation = NULL;
    inline static PxPhysics*                pxPhysics = NULL;
    inline static PxDefaultCpuDispatcher*   pxDispatcher = NULL;
    inline static PxScene*                  pxScene = NULL;
    inline static PxMaterial*               pxMaterial = NULL;
    inline static PxPvd*                    pxPvd = NULL;

    HandleContact* myCallback = new HandleContact();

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
    PxDefaultAllocator      GetDefaultAllocator() noexcept      { return pxAllocator; }
    PxDefaultErrorCallback  GeDefaultErrorCallback() noexcept   { return pxErrorCallback; }
    PxFoundation*           GetFoundation() noexcept            { return pxFoundation; }
    PxPhysics*              GetPhysics() noexcept               { return pxPhysics; }
    PxDefaultCpuDispatcher* GetDefaultCpuDispatcher() noexcept  { return pxDispatcher; }
    PxScene*                GetScene() noexcept                 { return pxScene; }
    PxMaterial*             GetMaterial() noexcept              { return pxMaterial; }
    PxPvd*                  GetPvd() noexcept                   { return pxPvd; }

	HandleContact* GetHandleContact() noexcept { return myCallback; }

    // ==================================================================================================================================================== //
    // ======================================================================== UTILS ===================================================================== //
    // ==================================================================================================================================================== //

    bool isActorInAreaVehicule(PxRigidActor* actor) const;
    PxQuat GetQuaternionWithPos(PxVec3 centerToPosOBJ);
    PxVec3 GetVecCenterPosOBJWithBlenderQuat(PxQuat quatBlender);

    PxRigidDynamic* CreateBoxRigidDynamic(PxTransform transform, PxVec3 size, float density, STypeObject::Enum typeObject);
    PxRigidStatic*  CreateBoxRigidStatic(PxTransform transform, PxVec3 size, bool isTrigger, STypeObject::Enum typeObject);

    PxRigidDynamic* CreateSphereRigidDynamic(PxTransform transform, float radius, STypeObject::Enum typeObject);
    PxRigidStatic*  CreateSphereRigidStatic(PxTransform transform, float radius, STypeObject::Enum typeObject);
    
    PxRigidDynamic* CreateDynamicWithCooking(PxTransform transform, std::string fileName, std::string filePath, STypeObject::Enum typeObject);
    PxRigidStatic*  CreateStaticWithCooking(PxTransform transform, std::string fileName, std::string filePath, float diffScale, bool isSceneQueryNeeded, STypeObject::Enum typeObject);

    PxTriangleMesh* CookMeshToShape(ChargeurOBJ chargeur, const std::string& savePath);
    PxTriangleMesh* LoadCookedMesh(std::string& savePath);

    PxRigidStatic* CreateStaticHullWithCooking(PxTransform transform, std::string fileName, std::string filePath, bool isSceneQueryNeeded, STypeObject::Enum typeObject);
    PxConvexMesh*  CookHullToShape(ChargeurOBJ chargeur, const std::string& savePath);
    PxConvexMesh*  LoadCookedHull(std::string& savePath);
};
