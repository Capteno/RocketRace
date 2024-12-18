#pragma once

#include <vector>
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/PhysXDynamicObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/Vehicle.h"
#include "ChargeurOBJ.h" 
#include "handleContact.h" 
#include "GameObject/TypeObject.h" 

#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"

#include "../physx/snippets/snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h"
#include "../physx/snippets/snippetvehicle2common/serialization/BaseSerialization.h"
#include "../physx/snippets/snippetvehicle2common/serialization/EngineDrivetrainSerialization.h"
#include "../physx/snippets/snippetvehicle2common/SnippetVehicleHelpers.h"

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

	void SetPhysXDiabled(bool disabled) { PhysXDisabled = disabled; }
	bool GetPhysXDisabled() { return PhysXDisabled; }

    // Méthodes de gestion de la physique
    void InitPhysics(bool interactive);
    void StepPhysics(bool interactive);
    void CleanupPhysics(bool interactive);

    // Getters objets PhysX
    PxDefaultAllocator      GetDefaultAllocator()       { return pxAllocator; }
    PxDefaultErrorCallback  GeDefaultErrorCallback()    { return pxErrorCallback; }
    PxFoundation*           GetFoundation()             { return pxFoundation; }
    PxPhysics*              GetPhysics()                { return pxPhysics; }
    PxDefaultCpuDispatcher* GetDefaultCpuDispatcher()   { return pxDispatcher; }
    PxScene*                GetScene()                  { return pxScene; }
    PxMaterial*             GetMaterial()               { return pxMaterial; }
    PxPvd*                  GetPvd()                    { return pxPvd; }

	HandleContact* GetHandleContact() { return myCallback; }

    // ==================================================================================================================================================== //
    // ======================================================================== UTILS ===================================================================== //
    // ==================================================================================================================================================== //

    bool isActorInAreaVehicule(PxRigidActor* actor);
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
