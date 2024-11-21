#pragma once

#include <ctype.h>
#include <vector>
#include "PxPhysicsAPI.h"

using namespace physx;

class HandleContact : public PxSimulationEventCallback, public PxContactModifyCallback
{
public:
	void onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs);
	void onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs);

	void onTrigger(PxTriggerPair* pairs, PxU32 count) override;
	void onWake(PxActor** actors, PxU32 count) override {}
	void onSleep(PxActor** actors, PxU32 count) override {}
	void onAdvance(const PxRigidBody* const* bodyBuffer, const PxTransform* poseBuffer, const PxU32 count) override {}
	void onConstraintBreak(PxConstraintInfo* constraints, PxU32 count) override {}

	void HandleCameraHardObjectContact(const PxContactPair* pairs, PxU32 indicePair);
	void HandleVehiculeBoostContact(const PxTriggerPair* pairs, PxU32 indicePair);
};
