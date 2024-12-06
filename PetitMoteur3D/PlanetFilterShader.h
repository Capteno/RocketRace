#pragma once

#include "fstream"
#include "iostream"

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "GameObject/TypeObject.h"

PxFilterFlags PlanetFilterShader(PxFilterObjectAttributes attributes0, PxFilterData filterData0,
	PxFilterObjectAttributes attributes1, PxFilterData filterData1,
	PxPairFlags& pairFlags, const void* constantBlock, PxU32 constantBlockSize) {

	std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
	logFile << "Collisions detected : "
		<< "filterData0.word0 = " << filterData0.word0 << " | "
		<< "filterData1.word0 = " << filterData1.word0 << "\n";
	logFile.close();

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

	bool isCamera_HardObject	=	(filterData0.word0 == STypeObject::eCamera	 && filterData1.word0 == STypeObject::eHardObject) ||
									(filterData1.word0 == STypeObject::eCamera   && filterData0.word0 == STypeObject::eHardObject); 

	if (PxFilterObjectIsTrigger(attributes0) || PxFilterObjectIsTrigger(attributes1)) {
		pairFlags = PxPairFlag::eTRIGGER_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_FOUND;
		return PxFilterFlag::eDEFAULT;
	}

	if (isVehicle_Camera || isPlanet_Camera) {
		return PxFilterFlag::eKILL;
	}

	pairFlags |= PxPairFlag::eCONTACT_DEFAULT;

	if (isCamera_HardObject) {
		pairFlags = PxPairFlag::eDETECT_DISCRETE_CONTACT | PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_TOUCH_LOST | PxPairFlag::eNOTIFY_CONTACT_POINTS | PxPairFlag::eNOTIFY_TOUCH_PERSISTS;
	}

	if (isVehicle_Vache || isVehicle_Penguin) {
		pairFlags |= PxPairFlag::eMODIFY_CONTACTS;
	}

	if (isVehicle_DeadZone) {
		pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_CONTACT_POINTS;
	}

	return PxFilterFlag::eDEFAULT;
}