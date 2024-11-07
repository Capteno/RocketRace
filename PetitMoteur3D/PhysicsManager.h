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
	inline static PxDefaultAllocator		pxAllocator;
	inline static PxDefaultErrorCallback	pxErrorCallback;
	inline static PxFoundation*				pxFoundation = NULL;
	inline static PxPhysics*				pxPhysics = NULL;
	inline static PxDefaultCpuDispatcher*	pxDispatcher = NULL;
	inline static PxScene*					pxScene = NULL;
	inline static PxMaterial*				pxMaterial = NULL;
	inline static PxPvd*					pxPvd = NULL;

	inline static std::vector<PhysXDynamicObject*> dynamicObjects;
	inline static std::vector<PhysXStaticObject*> staticObjects;

	inline static DynamicMeshObject*		gravityCenter; // Le GameObject qui applique la gravité --- A METTRE AILLEURS
	inline static float						gravityValue; // Le GameObject qui applique la gravité --- A METTRE AILLEURS

public:
	static void InitPhysics(bool interactive);
	static void StepPhysics(bool /*interactive*/);
	static void CleanupPhysics(bool /*interactive*/);

	static PxDefaultAllocator GetDefaultAllocator() { return pxAllocator; }
	static PxDefaultErrorCallback GeDefaultErrorCallback() { return pxErrorCallback; }
	static PxFoundation* GetFoundation() { return pxFoundation; }
	static PxPhysics* GetPhysics() { return pxPhysics; }
	static PxDefaultCpuDispatcher* GetDefaultCpuDispatcher() { return pxDispatcher; }
	static PxScene* GetScene() { return pxScene; }
	static PxMaterial* GetMaterial() { return pxMaterial; }
	static PxPvd* GetPvd() { return pxPvd; }
	static DynamicMeshObject* GetGravityCenter() { return gravityCenter; }
	static float GetGravityValue() { return gravityValue; }

	static std::vector<PhysXDynamicObject*> GetDynamicObjects() { return dynamicObjects; }
	static void AddDynamicObject(PhysXDynamicObject* _dynamicObjects) { if (_dynamicObjects != nullptr) dynamicObjects.push_back(_dynamicObjects); }
	static std::vector<PhysXStaticObject*> GetStaticObjects() { return staticObjects; }
	static void AddStaticObject(PhysXStaticObject* _staticObjects) { if (_staticObjects != nullptr) staticObjects.push_back(_staticObjects); }

	static void AnimeScene(float tempsEcoule);

	static PxRigidActor* GetCameraToRemove();

	static void SetGravityCenter(DynamicMeshObject* _gravityCenter) {gravityCenter = _gravityCenter; } // --- A METTRE AILLEURS
	static void SetGravityCenterValue(float _gravityCenterValue) { gravityValue = _gravityCenterValue; } // --- A METTRE AILLEURS
};

