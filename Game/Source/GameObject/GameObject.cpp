#include "stdafx.h"
#include "GameObject/GameObject.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>
#include <DirectXMath.h>
using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	GameObject::GameObject(std::unique_ptr<Object3D> mesh, PhysicsBody body) :
		mesh(std::move(mesh)), physicsBody(std::move(body))
	{
		SyncMeshFromActor();
	}

	void GameObject::SyncMeshFromActor()
	{
		if (!physicsBody.Actor()) return;

		const PxTransform transform = physicsBody.Actor()->getGlobalPose();
		const XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // Car directX est main droite et physx main gauche
		const XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // ????? pas touché svp

		mesh->UpdateMatRotationTranslation(matRotation, matTrans);
	}

	void GameObject::SimulateGravity()
	{
		if (!physicsBody.Actor()) return;

		const PxVec3 vecOriginToObject = (INIT_TRANSFORM_PLANET.p - physicsBody.Actor()->getGlobalPose().p);

		const float norm = MASS_GRAVITY_CENTER * physicsBody.AsDynamic()->getMass() * GRAVITY_VALUE;
		const auto gravityForce = vecOriginToObject.getNormalized() * norm / (RADIUS_PLANET * RADIUS_PLANET);
		physicsBody.AsDynamic()->addForce(gravityForce);
	}
}
