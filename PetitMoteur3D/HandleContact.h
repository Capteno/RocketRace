#pragma once

#include <ctype.h>
#include <vector>
#include "PxPhysicsAPI.h"

using namespace physx;

class HandleContact : public PxSimulationEventCallback, public PxContactModifyCallback
{
private:
	bool stormContact = false;
	bool deadZoneContact = false;
	bool isInIceZone = false;


public:
	bool GetStormContact() { return stormContact; }
	bool GetDeadZoneContact() { return deadZoneContact; }
	bool GetIceZoneTrigger() { return isInIceZone; }

	void SetStormContact(bool _stormContact) { stormContact = _stormContact; }
	void SetDeadZoneContact(bool _deadZoneContact) { deadZoneContact = _deadZoneContact; }
	void SetIceZoneTrigger(bool _deadZoneContact) { isInIceZone = _deadZoneContact; }

	void onContactModify(PxContactModifyPair* const pairs, PxU32 nbPairs); 
	void onContactModifyCow(const PxShape* shape0, const PxShape* shape1);
	void onContactModifyPenguin(const PxShape* shape0, const PxShape* shape1);
	void onContactModifyPolarBear(const PxShape* shape0, const PxShape* shape1);

	void onTrigger(PxTriggerPair* pairs, PxU32 count) override;
	void onTriggerMysterieBox(PxShape* triggerShape);
	void onTriggerIceZone(const PxTriggerPair* pairs, PxU32 indicePair);

	void onContact(const PxContactPairHeader& pairHeader, const PxContactPair* pairs, PxU32 nbPairs);
	void onContactDeadZone(const PxContactPair* pairs, PxU32 indicePair);



	void onWake(PxActor** actors, PxU32 count) override {}
	void onSleep(PxActor** actors, PxU32 count) override {}
	void onAdvance(const PxRigidBody* const* bodyBuffer, const PxTransform* poseBuffer, const PxU32 count) override {}
	void onConstraintBreak(PxConstraintInfo* constraints, PxU32 count) override {}
	bool wasTouchingIceZone = false;
};
