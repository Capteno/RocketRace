#pragma once

#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"
using namespace physx;
class ObjectWithPhysxMesh;
struct PhysXData {
	inline static PxDefaultAllocator		pxAllocator;
	inline static PxDefaultErrorCallback	pxErrorCallback;
	inline static PxFoundation*				pxFoundation = NULL;
	inline static PxPhysics*				pxPhysics = NULL;
	inline static PxDefaultCpuDispatcher*	pxDispatcher = NULL;
	inline static PxScene*					pxScene = NULL;
	inline static PxMaterial*				pxMaterial = NULL;
	inline static PxPvd*					pxPvd = NULL;
	inline static ObjectWithPhysxMesh* gravityCenter; // Le GameObject qui applique la gravité
	inline static float gravityValue; // Le GameObject qui applique la gravité
};