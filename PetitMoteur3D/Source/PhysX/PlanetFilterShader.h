#pragma once

#include "GameObject/TypeObject.h"
#include "PhysX/PhysXManager.h"

#include <PxPhysicsAPI.h>

#include <iostream>

namespace PM3D
{
	physx::PxFilterFlags PlanetFilterShader(	physx::PxFilterObjectAttributes attributes0, physx::PxFilterData filterData0,
										physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
										physx::PxPairFlags& pairFlags, const void* /*constantBlock*/, physx::PxU32 /*constantBlockSize*/) {

		const bool isVehicle_DeadZone		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eDeadZone) ||
												(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eDeadZone);

		const bool isVehicle_Vache		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eVache) ||
											(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eVache);

		const bool isVehicle_Penguin		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePenguin) ||
												(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePenguin);

		const bool isVehicle_PolarBear	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePolarBear) ||
												(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePolarBear);

		const bool isVehicle_HardObject	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHardObject) ||
											(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHardObject);

		const bool isVehicle_Haybale		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHayBale) ||
												(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHayBale);

		const bool isVehicle_IceZoneIn	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceIn) ||
											(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceIn);

		const bool isVehicle_IceZoneOut	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceOut) ||
											(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceOut);

		pairFlags |= physx::PxPairFlag::eCONTACT_DEFAULT;

		// === ONCONTACTMODIFY === //

		if (isVehicle_Vache || isVehicle_Penguin || isVehicle_Haybale || isVehicle_HardObject || isVehicle_PolarBear){
			pairFlags |= physx::PxPairFlag::eMODIFY_CONTACTS;
		}

		// === Triggers === //

		if( (physx::PxFilterObjectIsTrigger(attributes0) || physx::PxFilterObjectIsTrigger(attributes1) )					&&
			((filterData0.word0 == STypeObject::eVehicule	|| filterData1.word0 == STypeObject::eVehicule)	||
			(filterData0.word0 == STypeObject::eVache		|| filterData1.word0 == STypeObject::eVache) )  ){
			pairFlags = physx::PxPairFlag::eTRIGGER_DEFAULT | physx::PxPairFlag::eNOTIFY_TOUCH_FOUND;
			return physx::PxFilterFlag::eDEFAULT;
		}

		// === ONCONTACT === //

		if (isVehicle_IceZoneIn || isVehicle_IceZoneOut || isVehicle_DeadZone) {
			pairFlags = physx::PxPairFlag::eDETECT_DISCRETE_CONTACT | physx::PxPairFlag::eNOTIFY_TOUCH_FOUND | physx::PxPairFlag::eNOTIFY_TOUCH_LOST | physx::PxPairFlag::eNOTIFY_CONTACT_POINTS | physx::PxPairFlag::eNOTIFY_TOUCH_PERSISTS;
		}

		return physx::PxFilterFlag::eDEFAULT;
	}
} // namespace PM3D
