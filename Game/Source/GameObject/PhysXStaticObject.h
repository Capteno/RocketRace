#pragma once

#include "GameObject/PhysicsBody.h"
#include "GameObject/PhysXObject.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class PhysXStaticObject : public PhysXObject {
	protected:
		PhysicsBody physicsBody;

	public:
		PhysXStaticObject() noexcept = default;
		PhysXStaticObject(PhysicsBody _physicsBody) noexcept;

		physx::PxRigidActor* GetRigidStatic() noexcept { return physicsBody.Actor(); }
	};
} // namespace RocketRace
