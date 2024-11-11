#pragma once

#include "fstream"
#include "iostream"

#include "PhysXManager.h"
#include "TypeObject.h"

PxFilterFlags PlanetFilterShader(PxFilterObjectAttributes attributes0, PxFilterData filterData0,
	PxFilterObjectAttributes attributes1, PxFilterData filterData1,
	PxPairFlags& pairFlags, const void* constantBlock, PxU32 constantBlockSize) {

	if (filterData0.word0 == STypeObject::ePlanet && filterData1.word0 == STypeObject::eGravityCenter ||
		filterData1.word0 == STypeObject::ePlanet && filterData0.word0 == STypeObject::eGravityCenter) {
		return PxFilterFlag::eSUPPRESS;
	}
	else {

		std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
		logFile << "Collisions detected : "
			<< "filterData0.word0 = " << filterData0.word0 << " | "
			<< "filterData1.word0 = " << filterData1.word0 << "\n";
		logFile.close();

		// Pour l'instant collision avec caméra pour test car marche pas avec véhicule
		if (filterData0.word0 == STypeObject::eCamera && filterData1.word0 == STypeObject::eEndCollade ||
			filterData1.word0 == STypeObject::eCamera && filterData0.word0 == STypeObject::eEndCollade) {
			PhysXManager::GetInstance().SetReachedEnd(true);
		}

		return PxFilterFlag::eDEFAULT;
	}
}