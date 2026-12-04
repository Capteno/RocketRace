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
	DynamicMeshObject::DynamicMeshObject() noexcept { rigidDynamic = nullptr; mesh = nullptr; }

	DynamicMeshObject::DynamicMeshObject(std::unique_ptr<Object3D> _mesh, PxRigidDynamic* _rigidDynamic) {
		rigidDynamic = _rigidDynamic;
		mesh = std::move(_mesh);

		Update();
	}

	void DynamicMeshObject::Update() {
		const PxTransform transform = rigidDynamic->getGlobalPose();

		const XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main gauche et physx main droite
		const XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, transform.q.w)); // Idem

		mesh->UpdateMatTranslation(matTrans);
		mesh->UpdateMatRotation(matRotation);
	}

	void DynamicMeshObject::SimulateGravity() {
		const PxVec3 vecOriginToObject = (INIT_TRANSFORM_PLANET.p - rigidDynamic->getGlobalPose().p);

		const float norm = MASS_GRAVITY_CENTER * rigidDynamic->getMass() * GRAVITY_VALUE;
		const auto gravityForce = vecOriginToObject.getNormalized() * norm / (RADIUS_PLANET* RADIUS_PLANET);
		rigidDynamic->addForce(gravityForce);
	}
} // namespace RocketRace
