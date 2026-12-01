#pragma once

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/PhysXDynamicObject.h"

class DynamicMeshObject : public DirectXMeshObject, public PhysXDynamicObject
{
public:
	DynamicMeshObject() noexcept;
	DynamicMeshObject(const DynamicMeshObject&) = default;
	DynamicMeshObject& operator=(const DynamicMeshObject&) = default;
	DynamicMeshObject(std::unique_ptr<Objet3D> _mesh, PxRigidDynamic* _rigidDynamic);

	void Update();

	void SimulateGravity();
};

