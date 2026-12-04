#pragma once

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/PhysXDynamicObject.h"
#include "MeshObject/Objet3D.h"

#include <PxPhysicsAPI.h>

#include <memory>

namespace PM3D
{
	class DynamicMeshObject : public DirectXMeshObject, public PhysXDynamicObject
	{
	public:
		DynamicMeshObject() noexcept;
		DynamicMeshObject(const DynamicMeshObject&) = default;
		DynamicMeshObject& operator=(const DynamicMeshObject&) = default;
		DynamicMeshObject(std::unique_ptr<Objet3D> _mesh, physx::PxRigidDynamic* _rigidDynamic);

		void Update();

		void SimulateGravity();
	};
} // namespace PM3D
