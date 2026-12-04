#pragma once

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/PhysXStaticObject.h"
#include "MeshObject/Object3D.h"

#include <PxPhysicsAPI.h>

#include <memory>

namespace RocketRace
{
	class StaticMeshObject : public DirectXMeshObject, public PhysXStaticObject {
	public:
		StaticMeshObject() noexcept;
		StaticMeshObject(const StaticMeshObject&) = default;
		StaticMeshObject& operator=(const StaticMeshObject&) = default;
		StaticMeshObject(std::unique_ptr<Object3D> _mesh, physx::PxRigidStatic* _rigidStatic);
	};
} // namespace RocketRace
