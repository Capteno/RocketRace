#pragma once

#include <PxPhysicsAPI.h>

namespace RocketRace
{
	class ContactListener : public physx::PxSimulationEventCallback, public physx::PxContactModifyCallback
	{
	private:
		// Contacts activables
		bool isStormContactEnabled		= true;
		bool isDeadZoneContactEnabled	= true;

		// Zone de glace
		bool isInIceZone				= false;

		void OnContactModifyAnimal(const physx::PxShape* shape0, const physx::PxShape* shape1, const char* sound);
		void OnTriggerPair(const physx::PxTriggerPair& current);
		void OnTriggerMysteryBox(physx::PxShape* triggerShape);
		void OnContactDeadZone(const physx::PxContactPair* pairs, physx::PxU32 indexPair);
		void OnVehicleDeath();

	public:
		// ===== Accesseurs =====
		bool IsStormContactEnabled() const noexcept { return isStormContactEnabled; }
		bool IsDeadZoneContactEnabled() const noexcept { return isDeadZoneContactEnabled; }
		bool IsInIceZone() const noexcept { return isInIceZone; }

		void SetStormContactEnabled(bool value) noexcept { isStormContactEnabled = value; }
		void SetDeadZoneContactEnabled(bool value) noexcept { isDeadZoneContactEnabled = value; }
		void SetInIceZone(bool value) noexcept { isInIceZone = value; }

		// ===== Callbacks PhysX =====
		void onContactModify(physx::PxContactModifyPair* const pairs, physx::PxU32 pairCount);
		void onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count) override;
		void onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, physx::PxU32 pairCount);

		// ===== Callbacks PhysX inutilisés =====
		// Corps vides, noms de paramètres commentés (C4100)
		void onWake(physx::PxActor** /*actors*/, physx::PxU32 /*count*/) noexcept override {}
		void onSleep(physx::PxActor** /*actors*/, physx::PxU32 /*count*/) noexcept override {}
		void onAdvance(const physx::PxRigidBody* const* /*bodyBuffer*/, const physx::PxTransform* /*poseBuffer*/, const physx::PxU32 /*count*/) noexcept override {}
		void onConstraintBreak(physx::PxConstraintInfo* /*constraints*/, physx::PxU32 /*count*/) noexcept override {}
	};
} // namespace RocketRace
