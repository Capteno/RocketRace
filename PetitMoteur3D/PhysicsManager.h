#pragma once

#include "PhysXData.h"
#include <vector>


class PhysicsManager
{
public:
	static void InitPhysics(bool interactive, PhysXData* pxData);
	static void StepPhysics(bool /*interactive*/, PhysXData* pxData, std::vector<ObjectWithPhysxMesh*> gameObjects);
	static void CleanupPhysics(bool /*interactive*/, PhysXData* pxData);
};

