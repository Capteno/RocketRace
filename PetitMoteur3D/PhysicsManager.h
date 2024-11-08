#pragma once

#include <vector>
#include "DynamicMeshObject.h"
#include "PhysXDynamicObject.h"
#include "PhysXStaticObject.h"
#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"

using namespace physx;

class PhysicsManager
{
private:
    // Constructeur et destructeur privés pour éviter toute instance extérieure
    PhysicsManager() = default;
    ~PhysicsManager() = default;

    // Interdiction de la copie et de l'affectation
    PhysicsManager(const PhysicsManager&) = delete;
    PhysicsManager& operator=(const PhysicsManager&) = delete;

    // Variables statiques utilisées pour gérer la physique
    inline static PxDefaultAllocator		pxAllocator;
    inline static PxDefaultErrorCallback	pxErrorCallback;
    inline static PxFoundation* pxFoundation = NULL;
    inline static PxPhysics* pxPhysics = NULL;
    inline static PxDefaultCpuDispatcher* pxDispatcher = NULL;
    inline static PxScene* pxScene = NULL;
    inline static PxMaterial* pxMaterial = NULL;
    inline static PxPvd* pxPvd = NULL;

    inline static std::vector<PhysXDynamicObject*>	dynamicObjects;
    inline static std::vector<PhysXStaticObject*>	staticObjects;

    inline static DynamicMeshObject* gravityCenter; // Le GameObject qui applique la gravité --- A METTRE AILLEURS
    inline static float						gravityValue; // Le GameObject qui applique la gravité --- A METTRE AILLEURS

public:
    // Accès à l'instance Singleton
    static PhysicsManager& GetInstance() {
        static PhysicsManager instance;  // Création de l'instance au premier appel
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

    void AnimeScene(float tempsEcoule);

    PxRigidActor* GetCameraToRemove();

    void SetGravityCenter(DynamicMeshObject* _gravityCenter) { gravityCenter = _gravityCenter; }
    void SetGravityCenterValue(float _gravityCenterValue) { gravityValue = _gravityCenterValue; }
};
