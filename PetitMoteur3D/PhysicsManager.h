#pragma once

#include <vector>
#include "DynamicMeshObject.h"
#include "PhysXDynamicObject.h"
#include "PhysXStaticObject.h"
#include "Vehicle.h"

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

class PhysicsManager
{
private:
    PhysicsManager() = default;
    ~PhysicsManager() = default;

    PhysicsManager(const PhysicsManager&) = delete;
    PhysicsManager& operator=(const PhysicsManager&) = delete;

    // Si l'on enlève inline static il y aura un bug lors du clean up
    inline static PxDefaultAllocator		pxAllocator;
    inline static PxDefaultErrorCallback	pxErrorCallback;
    inline static PxFoundation*             pxFoundation = NULL;
    inline static PxPhysics*                pxPhysics = NULL;
    inline static PxDefaultCpuDispatcher*   pxDispatcher = NULL;
    inline static PxScene*                  pxScene = NULL;
    inline static PxMaterial*               pxMaterial = NULL;
    inline static PxPvd*                    pxPvd = NULL;

    std::vector<PhysXDynamicObject*>	dynamicObjects;
    std::vector<PhysXStaticObject*>	staticObjects;
	VehicleObject* vehicleObject;

    DynamicMeshObject* gravityCenter;   // Le GameObject qui applique la gravité --- A METTRE AILLEURS
    float gravityValue;                 // Le GameObject qui applique la gravité --- A METTRE AILLEURS

public:
    static PhysicsManager& GetInstance() {
        static PhysicsManager instance;
        return instance;
    }

    // Méthodes de gestion de la physique
    void InitPhysics(bool interactive);
    void StepPhysics(bool interactive);
    void CleanupPhysics(bool interactive);

    PxDefaultAllocator GetDefaultAllocator() { return pxAllocator; }
    PxDefaultErrorCallback GeDefaultErrorCallback() { return pxErrorCallback; }
    PxFoundation* GetFoundation() { return pxFoundation; }
    PxPhysics* GetPhysics() { return pxPhysics; }
    PxDefaultCpuDispatcher* GetDefaultCpuDispatcher() { return pxDispatcher; }
    PxScene* GetScene() { return pxScene; }
    PxMaterial* GetMaterial() { return pxMaterial; }
    PxPvd* GetPvd() { return pxPvd; }
    DynamicMeshObject* GetGravityCenter() { return gravityCenter; }
    float GetGravityValue() { return gravityValue; }

    std::vector<PhysXDynamicObject*> GetDynamicObjects() { return dynamicObjects; }
    void AddDynamicObject(PhysXDynamicObject* _dynamicObjects) { if (_dynamicObjects != nullptr) dynamicObjects.push_back(_dynamicObjects); }
    std::vector<PhysXStaticObject*> GetStaticObjects() { return staticObjects; }
    void AddStaticObject(PhysXStaticObject* _staticObjects) { if (_staticObjects != nullptr) staticObjects.push_back(_staticObjects); }
	VehicleObject* GetVehicleObject() { return vehicleObject; }
	void SetVehicleObject(VehicleObject* _vehicleObject) { vehicleObject = _vehicleObject; }

    void AnimeScene(float tempsEcoule);

    PxRigidActor* GetCameraToRemove();

    void SetGravityCenter(DynamicMeshObject* _gravityCenter) { gravityCenter = _gravityCenter; }
    void SetGravityCenterValue(float _gravityCenterValue) { gravityValue = _gravityCenterValue; }
};
