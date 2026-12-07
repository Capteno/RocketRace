#pragma once

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/PhysXDynamicObject.h"
#include "MeshObject/Object3D.h"

#include <PxPhysicsAPI.h>

#include <memory>

namespace RocketRace
{
	class DynamicMeshObject : public DirectXMeshObject, public PhysXDynamicObject
	{
	public:
		DynamicMeshObject() noexcept;
		DynamicMeshObject(std::unique_ptr<Object3D> _mesh, PhysicsBody _physicsBody);

		void Update();

		void SimulateGravity();
	};
} // namespace RocketRace
