#include "stdafx.h"
#include "GameObject/PhysicsBody.h"

void RocketRace::PxReleaser::operator()(physx::PxRigidActor* rigidActor) const noexcept
{
	rigidActor->release();
}
