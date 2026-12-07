#pragma once

#include "GameObject/ObjectType.h"
#include "PhysX/PhysXManager.h"

#include <PxPhysicsAPI.h>

#include <iostream>

namespace RocketRace
{
	inline physx::PxFilterFlags PlanetFilterShader(	physx::PxFilterObjectAttributes attributes0, physx::PxFilterData filterData0,
										physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
										physx::PxPairFlags& pairFlags, const void* /*constantBlock*/, physx::PxU32 /*constantBlockSize*/) {

		pairFlags |= physx::PxPairFlag::eCONTACT_DEFAULT;

		// === ONCONTACTMODIFY === //

		if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Cow) || IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::Penguin) ||
			IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::HayBale) || IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::HardObject) ||
			IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::PolarBear)){
			pairFlags |= physx::PxPairFlag::eMODIFY_CONTACTS;
		}

		// === Triggers === //

		if( (physx::PxFilterObjectIsTrigger(attributes0) || physx::PxFilterObjectIsTrigger(attributes1) )					&&
			((filterData0.word0 == ToIndex(ObjectType::Vehicle)	|| filterData1.word0 == ToIndex(ObjectType::Vehicle))	||
			(filterData0.word0 == ToIndex(ObjectType::Cow)		|| filterData1.word0 == ToIndex(ObjectType::Cow)) )  ){
			pairFlags = physx::PxPairFlag::eTRIGGER_DEFAULT | physx::PxPairFlag::eNOTIFY_TOUCH_FOUND;
			return physx::PxFilterFlag::eDEFAULT;
		}

		// === ONCONTACT === //

		if (IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::DeadZone) ||
			IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::IceIn) ||
			IsPair(filterData0, filterData1, ObjectType::Vehicle, ObjectType::IceOut)) {
			pairFlags = physx::PxPairFlag::eDETECT_DISCRETE_CONTACT | physx::PxPairFlag::eNOTIFY_TOUCH_FOUND | physx::PxPairFlag::eNOTIFY_TOUCH_LOST | physx::PxPairFlag::eNOTIFY_CONTACT_POINTS | physx::PxPairFlag::eNOTIFY_TOUCH_PERSISTS;
		}

		return physx::PxFilterFlag::eDEFAULT;
	}
} // namespace RocketRace
