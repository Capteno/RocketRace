#pragma once

#include "fstream"
#include "iostream"

#include "PhysXManager.h"
#include "PlanetManager.h"
#include "GameObject/TypeObject.h"

PxFilterFlags PlanetFilterShader(PxFilterObjectAttributes attributes0, PxFilterData filterData0,
	PxFilterObjectAttributes attributes1, PxFilterData filterData1,
	PxPairFlags& pairFlags, const void* constantBlock, PxU32 constantBlockSize) {

	bool isPlanet_GravityCenter =	(filterData0.word0 == STypeObject::ePlanet   && filterData1.word0 == STypeObject::eGravityCenter) ||
									(filterData1.word0 == STypeObject::ePlanet   && filterData0.word0 == STypeObject::eGravityCenter);

	bool isPlanet_Vehicle		=	(filterData0.word0 == STypeObject::ePlanet   && filterData1.word0 == STypeObject::eVehicule) ||
									(filterData1.word0 == STypeObject::ePlanet	 && filterData0.word0 == STypeObject::eVehicule);

	bool isVehicle_RespawnColl	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eRespawnCollader) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eRespawnCollader);

	bool isVehicle_HardObject	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHardObject) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHardObject);

	bool isVehicle_Camera		=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eCamera) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eCamera);

	bool isVehicle_AtoBTrigg	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggBiomeAtoB) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggBiomeAtoB);

	bool isVehicle_BtoATrigg	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eTriggBiomeBtoA) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eTriggBiomeBtoA);

	bool isCamera_HardObject	=	(filterData0.word0 == STypeObject::eCamera && filterData1.word0 == STypeObject::eHardObject) ||
									(filterData1.word0 == STypeObject::eCamera && filterData0.word0 == STypeObject::eHardObject);

	if (isPlanet_GravityCenter || isVehicle_Camera) {
		return PxFilterFlag::eKILL; }

	pairFlags |= PxPairFlag::eCONTACT_DEFAULT;

	if (isVehicle_RespawnColl) { 
		MoteurWindows::GetInstance().SetGameState(ENDSCREEN);
		Chronometer::GetInstance().Pause();
	/*PhysXManager::GetInstance().NeedRespawn();*/ }

	if (isVehicle_AtoBTrigg) { /* A REMPLIR*/ }	// True pour A->B
	if (isVehicle_BtoATrigg) { /* A REMPLIR*/ } // False pour B->A

	if (isCamera_HardObject) { 
		pairFlags = PxPairFlag::eDETECT_DISCRETE_CONTACT | PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_TOUCH_LOST | PxPairFlag::eNOTIFY_CONTACT_POINTS | PxPairFlag::eNOTIFY_TOUCH_PERSISTS;
		std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
		logFile << "Collisions detected : "
			<< "filterData0.word0 = " << filterData0.word0 << " | "
			<< "filterData1.word0 = " << filterData1.word0 << "\n";
		logFile.close();
	}

	return PxFilterFlag::eDEFAULT;
}