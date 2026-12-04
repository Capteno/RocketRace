#pragma once

#include "GameObject/PhysXObject.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class PhysXDynamicObject : public PhysXObject {
	protected:
		physx::PxRigidBody* rigidDynamic;

	public:
		PhysXDynamicObject() noexcept;
		PhysXDynamicObject(const PhysXDynamicObject&) = default;
		PhysXDynamicObject& operator=(const PhysXDynamicObject&) = default;
		PhysXDynamicObject(physx::PxRigidBody* rigidDynamic) noexcept;
		virtual ~PhysXDynamicObject();

		physx::PxRigidBody* GetRigidDynamic() noexcept { return rigidDynamic; }
		void SetRigidDynamic(physx::PxRigidBody* _rigidDynamic) noexcept { rigidDynamic = _rigidDynamic; }
	};
} // namespace RocketRace
