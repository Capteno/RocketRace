#include "stdafx.h"
#include "StaticObject.h"

StaticObject::StaticObject() { rigidStatic = nullptr; }

StaticObject::StaticObject(PxRigidStatic* _rigidStatic) {

    // Init GameObject
    transform.p = _rigidStatic->getGlobalPose().p;
    transform.q = _rigidStatic->getGlobalPose().q;
    rigidStatic = _rigidStatic;
}