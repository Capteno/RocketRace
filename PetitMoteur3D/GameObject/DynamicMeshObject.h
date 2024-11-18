#pragma once

#include "DirectXMeshObject.h"
#include "PhysXDynamicObject.h"
#include "../WhenRendSimul.h"

class DynamicMeshObject : public DirectXMeshObject, public PhysXDynamicObject
{
public:
	DynamicMeshObject();
	DynamicMeshObject(const DynamicMeshObject&) = default;
	DynamicMeshObject& operator=(const DynamicMeshObject&) = default;
	DynamicMeshObject(std::unique_ptr<Objet3D> _mesh, PxRigidDynamic* _rigidDynamic, SWhenRendSimul::Enum whenRenderSimul);

	void Update();

	void SimulateGravity();
};

