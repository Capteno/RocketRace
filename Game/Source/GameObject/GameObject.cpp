#include "stdafx.h"
#include "GameObject/GameObject.h"
#include "Utils/Constants.h"
#include "Utils/Conversions.h"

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
		const XMMATRIX matTrans = XMMatrixTranslationFromVector(ToDirectX(transform.p));
		const XMMATRIX matRotation = XMMatrixRotationQuaternion(ToDirectX(transform.q));

		drawable->UpdateMatRotationTranslation(matRotation, matTrans);
	}

	void GameObject::SimulateGravity()
	{
		if (!physicsBody.Actor()) return;

		const PxVec3 toPlanetCenter = (INIT_TRANSFORM_PLANET.p - physicsBody.Actor()->getGlobalPose().p).getNormalized();
		physicsBody.AsDynamic()->addForce(toPlanetCenter * PLANET_GRAVITY, PxForceMode::eACCELERATION);
	}
}
