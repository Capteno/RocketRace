#pragma once

#include <vector>

#include "DynamicMeshObject.h"
#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"

using namespace physx;

class DynamicMeshObjectOld;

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
	inline static DynamicMeshObject*		gravityCenter; // Le GameObject qui applique la gravité --- A METTRE AILLEURS
	inline static float						gravityValue; // Le GameObject qui applique la gravité --- A METTRE AILLEURS

public:
	static void InitPhysics(bool interactive);
	static void StepPhysics(bool /*interactive*/, std::vector<DynamicMeshObject*> gameObjects);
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

	static void SetGravityCenter(DynamicMeshObject* _gravityCenter) {gravityCenter = _gravityCenter; }
	static void SetGravityCenterValue(float _gravityCenterValue) { gravityValue = _gravityCenterValue; }
};

