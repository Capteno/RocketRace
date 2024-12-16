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

	bool isVehicle_PolarBear	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::ePolarBear) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::ePolarBear);

	bool isVehicle_HardObject	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHardObject) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHardObject);

	bool isVehicle_Haybale		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHayBale) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHayBale);

	bool isVehicle_IceZoneIn	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceIn) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceIn);

	/*bool isVehicle_IceZoneOut	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eIceOut) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eIceOut);*/

	bool isPenguin_IceIn		=	(filterData0.word0 == STypeObject::ePenguin && filterData1.word0 == STypeObject::eIceIn) ||
									(filterData1.word0 == STypeObject::ePenguin && filterData0.word0 == STypeObject::eIceIn);
	bool isPolarBear_IceIn		=	(filterData0.word0 == STypeObject::ePolarBear && filterData1.word0 == STypeObject::eIceIn) ||
									(filterData1.word0 == STypeObject::ePolarBear && filterData0.word0 == STypeObject::eIceIn);

	bool isHardObject_Ice		=	(filterData0.word0 == STypeObject::eHardObject && filterData1.word0 == STypeObject::eIceIn) ||
									(filterData1.word0 == STypeObject::eHardObject && filterData0.word0 == STypeObject::eIceIn);

	bool isHardObject_Storm		=	(filterData0.word0 == STypeObject::eHardObject && filterData1.word0 == STypeObject::eTriggerStorm) ||
									(filterData1.word0 == STypeObject::eHardObject && filterData0.word0 == STypeObject::eTriggerStorm);

	bool isCamera_Ice			=	(filterData0.word0 == STypeObject::eCamera && filterData1.word0 == STypeObject::eIceIn) ||
									(filterData1.word0 == STypeObject::eCamera && filterData0.word0 == STypeObject::eIceIn);


	if (isVehicle_IceZoneIn) {
		pairFlags = PxPairFlag::eTRIGGER_DEFAULT;
		pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_TOUCH_LOST;
		return PxFilterFlag::eDEFAULT;
	}

	//if (isVehicle_IceZoneOut) {
	//	pairFlags = PxPairFlag::eTRIGGER_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_LOST;
	//	return PxFilterFlag::eDEFAULT;
	//}
	

	if (isVehicle_Camera || isPlanet_Camera || isPenguin_IceIn || isPolarBear_IceIn) { //|| isPenguin_IceOut || isPolarBear_IceOut || isHardObject_Ice || isHardObject_Storm || isCamera_Ice
		return PxFilterFlag::eKILL;
	}

	pairFlags |= PxPairFlag::eCONTACT_DEFAULT;

	if (isVehicle_Vache || isVehicle_Penguin || isVehicle_Haybale || isVehicle_HardObject || isVehicle_PolarBear){
		pairFlags |= PxPairFlag::eMODIFY_CONTACTS;
	}

	if (isVehicle_DeadZone) {
		pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_CONTACT_POINTS;
	}


	if ((PxFilterObjectIsTrigger(attributes0) || PxFilterObjectIsTrigger(attributes1)) &&
		((filterData0.word0 == STypeObject::eVehicule || filterData1.word0 == STypeObject::eVehicule) ||
		(filterData0.word0 == STypeObject::eVache || filterData1.word0 == STypeObject::eVache))) {
		pairFlags = PxPairFlag::eTRIGGER_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_FOUND;
		return PxFilterFlag::eDEFAULT;
	}



	return PxFilterFlag::eDEFAULT;
}