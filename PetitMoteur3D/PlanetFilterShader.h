#pragma once

#include "fstream"
#include "iostream"

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "GameObject/TypeObject.h"

PxFilterFlags PlanetFilterShader(PxFilterObjectAttributes attributes0, PxFilterData filterData0,
	PxFilterObjectAttributes attributes1, PxFilterData filterData1,
	PxPairFlags& pairFlags, const void* constantBlock, PxU32 constantBlockSize) {

	bool isPlanet_Camera		=	(filterData0.word0 == STypeObject::ePlanet && filterData1.word0 == STypeObject::eCamera) ||
									(filterData1.word0 == STypeObject::ePlanet && filterData0.word0 == STypeObject::eCamera);

	bool isVehicle_Camera		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eCamera) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eCamera);

	bool isVehicle_DeadZone		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eDeadZone) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eDeadZone);

	bool isVehicle_Vache		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eVache) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eVache);

	bool isVehicle_Penguin		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePenguin) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePenguin);

	bool isVehicle_HardObject	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHardObject) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHardObject);

	bool isVehicle_Haybale		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHayBale) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHayBale);

	bool isVehicle_IceZone		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIce) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIce);

	bool isPenguin_Ice			=	(filterData0.word0 == STypeObject::ePenguin && filterData1.word0 == STypeObject::eIce) ||
									(filterData1.word0 == STypeObject::ePenguin && filterData0.word0 == STypeObject::eIce);

	if (PxFilterObjectIsTrigger(attributes0) || PxFilterObjectIsTrigger(attributes1)) {
		pairFlags = PxPairFlag::eTRIGGER_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_FOUND;
		return PxFilterFlag::eDEFAULT;
	}

	if (isVehicle_Camera || isPlanet_Camera || isPenguin_Ice) {
		return PxFilterFlag::eKILL;
	}

	pairFlags |= PxPairFlag::eCONTACT_DEFAULT;

	if (isVehicle_Vache || isVehicle_Penguin || isVehicle_Haybale || isVehicle_HardObject){
		pairFlags |= PxPairFlag::eMODIFY_CONTACTS;
	}

	if (isVehicle_DeadZone /* || isVehicle_IceZone*/) {
		pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_CONTACT_POINTS;
	}

	if (isVehicle_IceZone) {
		pairFlags = PxPairFlag::eTRIGGER_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_TOUCH_LOST;
		return PxFilterFlag::eDEFAULT;
	}

	return PxFilterFlag::eDEFAULT;
}