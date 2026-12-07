#include "stdafx.h"
#include "GameObject/DynamicMeshObject.h"

#include "MeshObject/Object3D.h"
#include "PhysX/PhysXManager.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	DynamicMeshObject::DynamicMeshObject() noexcept { mesh = nullptr; }

	DynamicMeshObject::DynamicMeshObject(std::unique_ptr<Object3D> _mesh, PhysicsBody _physicsBody) :
		DirectXMeshObject(std::move(_mesh)), PhysXDynamicObject(std::move(_physicsBody))
	{
		Update();
	}

	void DynamicMeshObject::Update() {
		const PxTransform transform = physicsBody.Actor()->getGlobalPose();

		const XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
		const XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, transform.q.w)); // Idem

		mesh->UpdateMatTranslation(matTrans);
		mesh->UpdateMatRotation(matRotation);
	}

	void DynamicMeshObject::SimulateGravity() {
		const PxVec3 vecOriginToObject = (INIT_TRANSFORM_PLANET.p - physicsBody.Actor()->getGlobalPose().p);

		const float norm = MASS_GRAVITY_CENTER * physicsBody.AsDynamic()->getMass() * GRAVITY_VALUE;
		const auto gravityForce = vecOriginToObject.getNormalized() * norm / (RADIUS_PLANET* RADIUS_PLANET);
		physicsBody.AsDynamic()->addForce(gravityForce);
	}
} // namespace RocketRace
