#pragma once

#include "DirectXMeshObject.h"
#include "PhysXDynamicObject.h"

class DynamicMeshObject : public DirectXMeshObject, public PhysXDynamicObject
{
public:
	DynamicMeshObject();
	DynamicMeshObject(const DynamicMeshObject&) = default;
	DynamicMeshObject& operator=(const DynamicMeshObject&) = default;
	DynamicMeshObject(std::unique_ptr<CObjet3D> _mesh, PxRigidDynamic* _rigidDynamic);

	void Update();
};

