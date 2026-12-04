#pragma once

#include "GameObject/PhysXObject.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class PhysXStaticObject : public PhysXObject {
	protected:
		physx::PxRigidStatic* rigidStatic;

	public:
		PhysXStaticObject() noexcept;
		PhysXStaticObject(const PhysXStaticObject&) = default;
		PhysXStaticObject& operator=(const PhysXStaticObject&) = default;
		PhysXStaticObject(physx::PxRigidStatic* _rigidStatic) noexcept;
		virtual ~PhysXStaticObject();

		physx::PxRigidStatic* GetRigidStatic() noexcept { return rigidStatic; }
		void SetRigidStatic(physx::PxRigidStatic* _rigidStatic) noexcept { rigidStatic = _rigidStatic; }
	};
} // namespace RocketRace
