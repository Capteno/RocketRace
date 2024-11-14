#pragma once

#include "fstream"
#include "iostream"

#include "PhysXManager.h"
#include "TypeObject.h"

PxFilterFlags PlanetFilterShader(PxFilterObjectAttributes attributes0, PxFilterData filterData0,
	PxFilterObjectAttributes attributes1, PxFilterData filterData1,
	PxPairFlags& pairFlags, const void* constantBlock, PxU32 constantBlockSize) {

	bool isPlanet_GravityCenter =	(filterData0.word0 == STypeObject::ePlanet && filterData1.word0 == STypeObject::eGravityCenter) ||
									(filterData1.word0 == STypeObject::ePlanet && filterData0.word0 == STypeObject::eGravityCenter);

	bool isPlanet_Vehicle		=	(filterData0.word0 == STypeObject::ePlanet && filterData1.word0 == STypeObject::eVehicule) ||
									(filterData1.word0 == STypeObject::ePlanet && filterData0.word0 == STypeObject::eVehicule);

	bool isVehicle_RespawnColl	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eRespawnCollader) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eRespawnCollader);

	bool isVehicle_HardObject	=	(filterData0.word0 == STypeObject::eVehicule && filterData1.word0 == STypeObject::eHardObject) ||
									(filterData1.word0 == STypeObject::eVehicule && filterData0.word0 == STypeObject::eHardObject);

	if (isPlanet_GravityCenter || isPlanet_Vehicle) {
		return PxFilterFlag::eKILL; }

	std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
	logFile << "Collisions detected : "
		<< "filterData0.word0 = " << filterData0.word0 << " | "
		<< "filterData1.word0 = " << filterData1.word0 << "\n";
	logFile.close();

	if (isVehicle_RespawnColl) { PhysXManager::GetInstance().NeedRespawn(); }

	pairFlags |= PxPairFlag::eCONTACT_DEFAULT;
	return PxFilterFlag::eDEFAULT;
}