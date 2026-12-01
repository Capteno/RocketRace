#pragma once

#include <ctype.h>
#include <vector>
#include "PxPhysicsAPI.h"

using namespace physx;

class HandleContact : public PxSimulationEventCallback, public PxContactModifyCallback
{
private:
	bool stormContact		= true;
	bool deadZoneContact	= true;
	bool isInIceZone		= false;

public:
	bool GetStormContact() const noexcept { return stormContact; }
	bool GetDeadZoneContact() const noexcept { return deadZoneContact; }
	bool GetIceZoneTrigger() const noexcept { return isInIceZone; }

	void SetStormContact(bool _stormContact) noexcept { stormContact = _stormContact; }
	void SetDeadZoneContact(bool _deadZoneContact) noexcept { deadZoneContact = _deadZoneContact; }
	void SetIceZoneTrigger(bool _deadZoneContact) noexcept { isInIceZone = _deadZoneContact; }

	void onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs); 
	void onContactModifyCow(const PxShape* shape0, const PxShape* shape1);
	void onContactModifyPenguin(const PxShape* shape0, const PxShape* shape1);
	void onContactModifyPolarBear(const PxShape* shape0, const PxShape* shape1);

	void onTrigger(PxTriggerPair* pairs, PxU32 count) override;
	void onTriggerMysterieBox(PxShape* triggerShape);
	void onTriggerIceZone(const PxTriggerPair* pairs, PxU32 indicePair);

	void onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs);
	void onContactDeadZone(const PxContactPair* pairs, PxU32 indicePair);

	void onWake(PxActor** actors, PxU32 count) noexcept override {}
	void onSleep(PxActor** actors, PxU32 count) noexcept override {}
	void onAdvance(const PxRigidBody* const* bodyBuffer, const PxTransform* poseBuffer, const PxU32 count) noexcept override {}
	void onConstraintBreak(PxConstraintInfo* constraints, PxU32 count) noexcept override {}
	bool wasTouchingIceZone = false;
};
