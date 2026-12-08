#pragma once

#include "GameObject/PhysicsBody.h"
#include "MeshObject/Object3D.h"

namespace RocketRace
{
	class GameObject {
	public:
		GameObject(std::unique_ptr<Object3D> mesh, PhysicsBody body);   // appelle SyncMeshFromActor()
		virtual ~GameObject() = default;
		GameObject(const GameObject&) = delete;
		GameObject& operator=(const GameObject&) = delete;

		virtual void Update() {}                  // seuls les animaux la redéfinissent

		Object3D* GetMesh() const noexcept { return mesh.get(); }
		physx::PxRigidActor* GetActor() const noexcept { return physicsBody.Actor(); }
		physx::PxRigidDynamic* GetRigidDynamic() const noexcept { return physicsBody.AsDynamic(); }

		void SyncMeshFromActor();	// pose PhysX → matrices DirectX
		void SimulateGravity();

	protected:
		std::unique_ptr<Object3D> mesh;
		PhysicsBody physicsBody;
	};
} // namespace RocketRace
