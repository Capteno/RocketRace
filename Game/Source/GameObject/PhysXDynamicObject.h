#pragma once

#include "GameObject/PhysicsBody.h"
#include "GameObject/PhysXObject.h"


#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class PhysXDynamicObject : public PhysXObject {
	protected:
		PhysicsBody physicsBody;

	public:
		PhysXDynamicObject() noexcept = default;
		PhysXDynamicObject(PhysicsBody _physicsBody) noexcept;

		physx::PxRigidBody* GetRigidDynamic() noexcept { return physicsBody.AsDynamic(); }
	};
} // namespace RocketRace
