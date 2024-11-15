#pragma once

#include <vector>
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/PhysXDynamicObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/Vehicle.h"
#include "ChargeurOBJ.h" 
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
    ~PhysXManager() = default;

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

    std::vector<PhysXDynamicObject*>	    dynamicObjects;
    std::vector<PhysXStaticObject*>	        staticObjects;

	Vehicle* pVehicle; // --- A CHANGER DE CLASSE PEUT ETRE

    bool needRespawn = false;

public:
    static PhysXManager& GetInstance() {
        static PhysXManager instance;
        return instance;
    }

    // Méthodes de gestion de la physique
    void InitPhysics(bool interactive);
    void StepPhysics(bool interactive);
    void AnimeScene(float tempsEcoule);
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

    // Getters des GameObject PhysX
    std::vector<PhysXDynamicObject*>    GetDynamicObjects() { return dynamicObjects; } 
    std::vector<PhysXStaticObject*>     GetStaticObjects()  { return staticObjects; } // Pas utile 

    void AddDynamicObject(PhysXDynamicObject* _dynamicObjects);
    void AddStaticObject(PhysXStaticObject* _staticObjects);

    void SimulateGravity();
    void RespawnVehicle();

    PxRigidActor* GetCameraToRemove(); // Permets de connaître la caméra qu'il faut retirer des objets de la scène de PhysX
    void NeedRespawn() { needRespawn = true; }

    // Getters & Setters a potentiellement changer de classe
    Vehicle* GetVehicleObject() { return pVehicle; }
    void SetVehicleObject(Vehicle* _pVehicleObject) { pVehicle = _pVehicleObject; }

    PxRigidDynamic* CreateBoxRigidDynamic(PxTransform transform, float xSize, float ySize, float zSize, STypeObject::Enum typeObject);
    PxRigidStatic*  CreateBoxRigidStatic(PxTransform transform, float xSize, float ySize, float zSize, STypeObject::Enum typeObject);
    PxRigidDynamic* CreateSphereRigidDynamic(PxTransform transform, float radius, STypeObject::Enum typeObject);
    PxRigidStatic*  CreateSphereRigidStatic(PxTransform transform, float radius, STypeObject::Enum typeObject);
    PxRigidDynamic* CreateDynamicWithCooking(PxTransform transform, std::string nomFichier, std::string nomChemin, STypeObject::Enum typeObject);
    PxRigidStatic*  CreateStaticWithCooking(PxTransform transform, std::string nomFichier, std::string nomChemin, STypeObject::Enum typeObject);

    PxTriangleMesh* CookMeshToShape(PM3D::ChargeurOBJ chargeur);
};
