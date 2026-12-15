#pragma once

#include <memory>
#include <PxPhysicsAPI.h>

namespace RocketRace
{
	struct PxReleaser
	{
		void operator()(physx::PxRigidActor* rigidActor) const noexcept;
	};

	class PhysicsBody {
	public:
		PhysicsBody() = default;
		explicit PhysicsBody(physx::PxRigidActor* rigidActor) noexcept : actor(rigidActor) {}

		physx::PxRigidActor* Actor() const noexcept { return actor.get(); }
		physx::PxRigidDynamic* AsDynamic() const noexcept {
			return actor ? actor->is<physx::PxRigidDynamic>() : nullptr;
		}

	private:
		std::unique_ptr<physx::PxRigidActor, PxReleaser> actor;
	};
} // namespace RocketRace
