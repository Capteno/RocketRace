#pragma once

#include "PhysXData.h"
#include <vector>


class PhysicsManager
{
public:
	static void InitPhysics(bool interactive, SPhysXData* pxData);
	static void StepPhysics(bool /*interactive*/, SPhysXData* pxData, std::vector<DynamicMeshObject*> gameObjects);
	static void CleanupPhysics(bool /*interactive*/, SPhysXData* pxData);
};

