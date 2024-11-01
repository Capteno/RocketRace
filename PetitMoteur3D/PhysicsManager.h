#pragma once

#include "PhysXData.h"

class PhysicsManager
{
public:
	static void InitPhysics(bool interactive, PhysXData* pxData);
	static void StepPhysics(bool /*interactive*/, PhysXData* pxData);
	static void CleanupPhysics(bool /*interactive*/, PhysXData* pxData);
};

