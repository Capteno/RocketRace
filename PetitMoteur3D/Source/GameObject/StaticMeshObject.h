#pragma once

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "MeshObject/Objet3D.h"

#include <PxPhysicsAPI.h>

#include <memory>

namespace PM3D
{
	class StaticMeshObject : public DirectXMeshObject, public PhysXStaticObject {
	public:
		StaticMeshObject() noexcept;
		StaticMeshObject(const StaticMeshObject&) = default;
		StaticMeshObject& operator=(const StaticMeshObject&) = default;
		StaticMeshObject(std::unique_ptr<Objet3D> _mesh, physx::PxRigidStatic* _rigidStatic);
	};
} // namespace PM3D
