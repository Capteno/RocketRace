#include "stdafx.h"
#include "PhysicsManager.h"
#include "DynamicMeshObject.h"
void PhysicsManager::InitPhysics(bool interactive, SPhysXData* pxData) {
	pxData->pxFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, pxData->pxAllocator, pxData->pxErrorCallback);

	pxData->pxPvd = PxCreatePvd(*pxData->pxFoundation);
	PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);
	pxData->pxPvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
	pxData->pxPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *pxData->pxFoundation, PxTolerancesScale(), true, pxData->pxPvd);

	PxSceneDesc sceneDesc(pxData->pxPhysics->getTolerancesScale());
	//sceneDesc.gravity = PxVec3(0.0f, -9.81f, 0.0f);
	pxData->pxDispatcher = PxDefaultCpuDispatcherCreate(2);
	sceneDesc.cpuDispatcher = pxData->pxDispatcher;
	sceneDesc.filterShader = PxDefaultSimulationFilterShader;
	//sceneDesc.filterShader = CustomFilterShader;//PxDefaultSimulationFilterShader; 
	//sceneDesc.simulationEventCallback = myCallback;
	pxData->pxScene = pxData->pxPhysics->createScene(sceneDesc);

	PxPvdSceneClient* pvdClient = pxData->pxScene->getScenePvdClient();
	if (pvdClient)
	{
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
	}
	pxData->pxMaterial = pxData->pxPhysics->createMaterial(0.5f, 0.5f, 0.5f);
}

void PhysicsManager::StepPhysics(bool /*interactive*/, SPhysXData* pxData, std::vector<DynamicMeshObject*> gameObjects) {
	const int n = pxData->pxScene->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC);
	PxActor** buffer = new PxActor * [n];
	pxData->pxScene->getActors(PxActorTypeFlag::eRIGID_DYNAMIC, buffer, n);
	/*for (int i = 0; i < n; i++) {
		PxRigidDynamic* rigidDynamic = (PxRigidDynamic*)buffer[i];
		rigidDynamic->addForce(PxVec3(0, 0, 100));
	}*/
	float massCenter = pxData->gravityCenter->GetRigidDynamic()->getMass();
	for (auto gameobject : gameObjects) { 
		PxVec3 vec = (pxData->gravityCenter->GetRigidDynamic()->getGlobalPose().p - gameobject->GetRigidDynamic()->getGlobalPose().p);
		float sqrdist = vec.magnitudeSquared();
		if (sqrdist > 0) {
			float norm = massCenter * gameobject->GetRigidDynamic()->getMass() * pxData->gravityValue;
			//sqrdist = 1;
			auto gravityForce = vec.getNormalized() * norm / sqrdist;
			gameobject->GetRigidDynamic()->addForce(gravityForce*200);
		}
		
	}
	pxData->pxScene->simulate(1.0f / 60.0f); // 60 FPS
	pxData->pxScene->fetchResults(true);
}

void PhysicsManager::CleanupPhysics(bool /*interactive*/, SPhysXData* pxData) {
	PX_RELEASE(pxData->pxScene);
	PX_RELEASE(pxData->pxDispatcher);
	PX_RELEASE(pxData->pxPhysics);
	if (pxData->pxPvd)
	{
		PxPvdTransport* transport = pxData->pxPvd->getTransport();
		PX_RELEASE(pxData->pxPvd);
		PX_RELEASE(transport);
	}
	PX_RELEASE(pxData->pxFoundation);

	printf("RocketRace done.\n");
}