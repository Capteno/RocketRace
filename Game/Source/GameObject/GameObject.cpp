#include "stdafx.h"
#include "GameObject/GameObject.h"
#include "Utils/Constants.h"

#include <PxPhysicsAPI.h>
#include <DirectXMath.h>
using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	GameObject::GameObject(std::unique_ptr<Drawable> drawable, PhysicsBody body) :
		drawable(std::move(drawable)), physicsBody(std::move(body))
	{
		SyncDrawableFromActor();
	}

	void GameObject::SyncDrawableFromActor()
	{
		if (!physicsBody.Actor()) return;

		const PxTransform transform = physicsBody.Actor()->getGlobalPose();
		const XMMATRIX matTrans = XMMatrixTranslation(-transform.p.x, transform.p.y, transform.p.z); // PhysX est en repère main droite, le rendu en main gauche : X inversé
		const XMMATRIX matRotation = XMMatrixRotationQuaternion(XMVectorSet(-transform.q.x, transform.q.y, transform.q.z, -transform.q.w)); // miroir X d'un quaternion : (x, -y, -z, w), écrit sous sa forme opposée (-x, y, z, -w) qui donne la même rotation

		drawable->UpdateMatRotationTranslation(matRotation, matTrans);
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
