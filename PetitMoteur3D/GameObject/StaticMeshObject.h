#pragma once

#include "DirectXMeshObject.h"
#include "PhysXStaticObject.h"

class StaticMeshObject : public DirectXMeshObject, public PhysXStaticObject {
public:
	StaticMeshObject();
	StaticMeshObject(const StaticMeshObject&) = default;
	StaticMeshObject& operator=(const StaticMeshObject&) = default;
	StaticMeshObject(std::unique_ptr<Objet3D> _mesh, PxRigidStatic* _rigidStatic, bool isInBiomeA);
};

