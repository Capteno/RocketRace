#pragma once

#include <PxPhysicsAPI.h>

#include <ctype.h>

namespace RocketRace
{
	class HandleContact : public physx::PxSimulationEventCallback, public physx::PxContactModifyCallback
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

		void onContactModify(physx::PxContactModifyPair* const pairs, physx::PxU32 nbPairs); 
		void onContactModifyCow(const physx::PxShape* shape0, const physx::PxShape* shape1);
		void onContactModifyPenguin(const physx::PxShape* shape0, const physx::PxShape* shape1);
		void onContactModifyPolarBear(const physx::PxShape* shape0, const physx::PxShape* shape1);

		void onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count) override;
		void onTriggerPair(const physx::PxTriggerPair& current);
		void onTriggerMysterieBox(physx::PxShape* triggerShape);
		void onTriggerIceZone(const physx::PxTriggerPair* pairs, physx::PxU32 indexPair);

		void onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, physx::PxU32 nbPairs);
		void onContactDeadZone(const physx::PxContactPair* pairs, physx::PxU32 indexPair);

		// Callbacks PhysX inutilisés : corps vides, noms de paramètres commentés (C4100)
		void onWake(physx::PxActor** /*actors*/, physx::PxU32 /*count*/) noexcept override {}
		void onSleep(physx::PxActor** /*actors*/, physx::PxU32 /*count*/) noexcept override {}
		void onAdvance(const physx::PxRigidBody* const* /*bodyBuffer*/, const physx::PxTransform* /*poseBuffer*/, const physx::PxU32 /*count*/) noexcept override {}
		void onConstraintBreak(physx::PxConstraintInfo* /*constraints*/, physx::PxU32 /*count*/) noexcept override {}
		bool wasTouchingIceZone = false;
	};
} // namespace RocketRace
