#include "stdafx.h"
#include "DynamicMeshObject.h"

DynamicMeshObject::DynamicMeshObject() { rigidDynamic = nullptr; mesh = nullptr; }

DynamicMeshObject::DynamicMeshObject(std::unique_ptr<CObjet3D> _mesh, PxRigidDynamic* _rigidDynamic) {
	transform.p = _rigidDynamic->getGlobalPose().p;
	transform.q = _rigidDynamic->getGlobalPose().q;
    rigidDynamic = _rigidDynamic;
    mesh = std::move(_mesh);
}

void DynamicMeshObject::Update() {
    auto newTransform = rigidDynamic->getGlobalPose();

    PxVec3 positionDiff = newTransform.p - transform.p;
    mesh->Move(positionDiff.x, positionDiff.y, positionDiff.z);

    PxQuat rotationDiff = newTransform.q * transform.q.getConjugate(); // Rotation relative
    //mesh->Rotate(rotationDiff.x, rotationDiff.y, rotationDiff.z, rotationDiff.w);

    transform = newTransform;
}
