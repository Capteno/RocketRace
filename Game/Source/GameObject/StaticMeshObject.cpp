#include "stdafx.h"
#include "GameObject/StaticMeshObject.h"

#include "MeshObject/Object3D.h"
#include "PhysX/PhysXManager.h"

#include <PxPhysicsAPI.h>

#include <memory>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	StaticMeshObject::StaticMeshObject() noexcept { rigidStatic = nullptr; mesh = nullptr; }

	StaticMeshObject::StaticMeshObject(std::unique_ptr<Object3D> _mesh, PxRigidStatic* _rigidStatic) {

		rigidStatic = _rigidStatic;
		mesh = std::move(_mesh);

		PxTransform transform = rigidStatic->getGlobalPose();
		XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main droite et physx main gauche
		XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // ????? pas touché svp

		mesh->UpdateMatTranslation(matTrans);
		mesh->UpdateMatRotation(matRotation);
	}
} // namespace RocketRace
