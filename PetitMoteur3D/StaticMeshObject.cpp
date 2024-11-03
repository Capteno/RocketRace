#include "stdafx.h"
#include "StaticMeshObject.h"

StaticMeshObject::StaticMeshObject() { rigidStatic = nullptr; mesh = nullptr; }

StaticMeshObject::StaticMeshObject(std::unique_ptr<CObjet3D> _mesh, PxRigidStatic* _rigidStatic) {

    // Init GameObject
    transform.p = _rigidStatic->getGlobalPose().p;
    transform.q = _rigidStatic->getGlobalPose().q;
    rigidStatic = _rigidStatic;
    mesh = std::move(_mesh);
}