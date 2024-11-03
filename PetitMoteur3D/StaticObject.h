#pragma once

#include "GameObject.h"


//==========Static, has physics, but no render===============
class StaticObject : public GameObject
{
private:
	PxRigidStatic* rigidStatic;

public:
	StaticObject();
	StaticObject(PxRigidStatic* _rigidStatic);

	PxRigidStatic* GetRigidStatic() { return rigidStatic; }
	void SetRigidStatic(PxRigidStatic* _rigidStatic) { rigidStatic = _rigidStatic; }
};

