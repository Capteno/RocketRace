#pragma once

#include "fstream"
#include "iostream"

#include "PhysX/PhysXManager.h"
#include "Space/PlanetManager.h"
#include "GameObject/TypeObject.h"

PxFilterFlags PlanetFilterShader(	PxFilterObjectAttributes attributes0, PxFilterData filterData0,
									PxFilterObjectAttributes attributes1, PxFilterData filterData1,
									PxPairFlags& pairFlags, const void* constantBlock, PxU32 constantBlockSize) {

	bool isVehicle_DeadZone		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eDeadZone) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eDeadZone);

	bool isVehicle_Vache		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eVache) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eVache);

	bool isVehicle_Penguin		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePenguin) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePenguin);

	bool isVehicle_PolarBear	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePolarBear) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePolarBear);

	bool isVehicle_HardObject	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHardObject) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHardObject);

	bool isVehicle_Haybale		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHayBale) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHayBale);

	bool isVehicle_IceZoneIn	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceIn) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceIn);

	bool isVehicle_IceZoneOut	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceOut) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceOut);
	
	pairFlags |= PxPairFlag::eCONTACT_DEFAULT;

	// === ONCONTACTMODIFY === //

	if (isVehicle_Vache || isVehicle_Penguin || isVehicle_Haybale || isVehicle_HardObject || isVehicle_PolarBear){
		pairFlags |= PxPairFlag::eMODIFY_CONTACTS;
	}

	// === Triggers === //

	if( (PxFilterObjectIsTrigger(attributes0) || PxFilterObjectIsTrigger(attributes1) )					&&
		((filterData0.word0 == STypeObject::eVehicule	|| filterData1.word0 == STypeObject::eVehicule)	||
		(filterData0.word0 == STypeObject::eVache		|| filterData1.word0 == STypeObject::eVache) )  ){
		pairFlags = PxPairFlag::eTRIGGER_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_FOUND;
		return PxFilterFlag::eDEFAULT;
	}

	// === ONCONTACT === //

	if (isVehicle_IceZoneIn || isVehicle_IceZoneOut || isVehicle_DeadZone) {
		pairFlags = PxPairFlag::eDETECT_DISCRETE_CONTACT | PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_TOUCH_LOST | PxPairFlag::eNOTIFY_CONTACT_POINTS | PxPairFlag::eNOTIFY_TOUCH_PERSISTS;
	}

	return PxFilterFlag::eDEFAULT;
}