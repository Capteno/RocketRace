#pragma once

#include "GameObject/PhysicsBody.h"
#include "MeshObject/Drawable.h"

namespace RocketRace
{
	class GameObject {
	public:
		GameObject(std::unique_ptr<Drawable> drawable, PhysicsBody body);   // appelle SyncDrawableFromActor()
		virtual ~GameObject() = default;
		GameObject(const GameObject&) = delete;
		GameObject& operator=(const GameObject&) = delete;

		virtual void Update() {}                  // seuls les animaux la redéfinissent

		Drawable* GetDrawable() const noexcept { return drawable.get(); }
		physx::PxRigidActor* GetActor() const noexcept { return physicsBody.Actor(); }
		physx::PxRigidDynamic* GetRigidDynamic() const noexcept { return physicsBody.AsDynamic(); }

		void SyncDrawableFromActor();	// pose PhysX → matrices DirectX
		void SimulateGravity();

	protected:
		std::unique_ptr<Drawable> drawable;
		PhysicsBody physicsBody;
	};
} // namespace RocketRace
