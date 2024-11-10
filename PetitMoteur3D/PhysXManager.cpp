#include "stdafx.h"
#include "PhysXManager.h"
#include "TypeObject.h"
#include "Constantes.h"
#include "Vehicle.h"

#include "fstream"
#include "iostream"

#include "../physx/snippets/snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h"
#include "../physx/snippets/snippetvehicle2common/serialization/BaseSerialization.h"
#include "../physx/snippets/snippetvehicle2common/serialization/EngineDrivetrainSerialization.h"
#include "../physx/snippets/snippetvehicle2common/SnippetVehicleHelpers.h"

//std::vector<PhysXDynamicObject*> PhysicsManager::dynamicObjects;
//std::vector<PhysXStaticObject*> PhysicsManager::staticObjects;

PxFilterFlags CustomFilterShader(	PxFilterObjectAttributes attributes0, PxFilterData filterData0,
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

void PhysXManager::InitPhysics(bool interactive) {

	pxFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, pxAllocator, pxErrorCallback);
	pxPvd = PxCreatePvd(*pxFoundation);
	PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);
	pxPvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
	pxPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *pxFoundation, PxTolerancesScale(), true, pxPvd);

	PxSceneDesc sceneDesc(pxPhysics->getTolerancesScale());
	sceneDesc.gravity = PxVec3(0.0f, 0.0f, 0.0f);
	//sceneDesc.gravity = PxVec3(0.0f, -9.81f, 0.0f);          // ============================================================ POUR TESTER LE VEHICULE

	pxDispatcher = PxDefaultCpuDispatcherCreate(1); // A un moment la valeur 1 était à 2
	sceneDesc.cpuDispatcher = pxDispatcher;
	sceneDesc.filterShader = CustomFilterShader;//PxDefaultSimulationFilterShader; 
	//sceneDesc.simulationEventCallback = myCallback;
	
	pxScene = pxPhysics->createScene(sceneDesc);
	PxPvdSceneClient* pvdClient = pxScene->getScenePvdClient();
	if (pvdClient)
	{
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
	}
	pxMaterial = pxPhysics->createMaterial(0.5f, 0.5f, 0.6f);

	PxInitVehicleExtension(*pxFoundation);
}

void PhysXManager::StepPhysics(bool /*interactive*/) {

	// ======================================== SIMULATION GRAVITE ======================================== //
	const int n = pxScene->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC);
	PxActor** buffer = new PxActor * [n];
	pxScene->getActors(PxActorTypeFlag::eRIGID_DYNAMIC, buffer, n);

	float massCenter = gravityCenter->GetRigidDynamic()->getMass();
	for (auto dynamicObject : dynamicObjects) {
		PxVec3 vec = (gravityCenter->GetRigidDynamic()->getGlobalPose().p - dynamicObject->GetRigidDynamic()->getGlobalPose().p);
		float sqrdist = vec.magnitudeSquared();
		if (sqrdist > 0) {
			float norm = massCenter * dynamicObject->GetRigidDynamic()->getMass() * GRAVITY_VALUE;
			auto gravityForce = vec.getNormalized() * norm / sqrdist;
			dynamicObject->GetRigidDynamic()->addForce(gravityForce);
		}
	}

	pVehicleObject->stepPhysics(1.0f / 60.0f);

	if (hasReachedEnd) {
		//pVehicleObject->GetRigidDynamic()->setGlobalPose(TRANSFORM_VEHICLE);
		pVehicleObject->GetVehicle()->destroy();

		pVehicleObject->initMaterialFrictionTable();
		pVehicleObject->initVehicle();

		PxInitVehicleExtension(*pxFoundation);

		hasReachedEnd = false;
	}

	pxScene->simulate(1.0f / 60.0f); // 60 FPS
	pxScene->fetchResults(true);
}

void PhysXManager::CleanupPhysics(bool /*interactive*/) {
	PxCloseVehicleExtension();

	PX_RELEASE(pxMaterial);
	PX_RELEASE(pxScene);
	PX_RELEASE(pxDispatcher);
	PX_RELEASE(pxPhysics);
	if (pxPvd)
	{
		PxPvdTransport* transport = pxPvd->getTransport();
		PX_RELEASE(pxPvd);
		PX_RELEASE(transport);
	}
	PX_RELEASE(pxFoundation);

	printf("RocketRace done.\n");
}

void PhysXManager::AnimeScene(float tempsEcoule) {
	for (auto& meshObject : dynamicObjects) {
		meshObject->Update();
	}

	for (auto& meshObject : staticObjects) {
		meshObject->Update();
	}

	pVehicleObject->Update();
}

PxRigidActor* PhysXManager::GetCameraToRemove() {
	PxU32 nbActors = PhysXManager::GetScene()->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC);
	std::vector<PxRigidActor*> actors(nbActors);
	PhysXManager::GetScene()->getActors(PxActorTypeFlag::eRIGID_DYNAMIC | PxActorTypeFlag::eRIGID_STATIC, reinterpret_cast<PxActor**>(&actors[0]), nbActors);

	for (int i = 0; i < nbActors; ++i) {
		PxShape* shapes[10];
		int nbShapes = actors[i]->getShapes(shapes, 10);
		for (int j = 0; j < nbShapes; ++j) {
			PxFilterData filterData = shapes[j]->getSimulationFilterData();
			if (filterData.word0 == STypeObject::eCamera) {
				return actors[i];
			}
		}
	}
	return nullptr;
}