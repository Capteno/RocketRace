#pragma once

#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "MeshObject/Mesh.h"

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	// Animal dynamique posé sur la planète, projeté vers l'avant du véhicule quand celui-ci le percute
	class Animal : public GameObject
	{
	public:
		void SetHit(bool value) noexcept { isHit = value; }

		virtual void Update() override;

	protected:
		Animal(const Mesh& mesh, physx::PxTransform transform, physx::PxVec3 halfSize, float density, float force, ObjectType objectType, bool isInBiomeA);

	private:
		float hitForce;
		bool isHit = false;
	};
} // namespace RocketRace
