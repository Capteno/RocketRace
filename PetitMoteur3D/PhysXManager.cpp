#include "stdafx.h"
#include "PhysXManager.h"
#include "TypeObject.h"
#include "Constantes.h"
#include "Vehicle.h"
#include "PlanetFilterShader.h"
#include "Chronometer.h"
#include "MoteurWindows.h"
#include "ChargeurOBJ.h" 

#include "../physx/snippets/snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h"
#include "../physx/snippets/snippetvehicle2common/serialization/BaseSerialization.h"
#include "../physx/snippets/snippetvehicle2common/serialization/EngineDrivetrainSerialization.h"
#include "../physx/snippets/snippetvehicle2common/SnippetVehicleHelpers.h"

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
	sceneDesc.filterShader = PlanetFilterShader;//PxDefaultSimulationFilterShader; 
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

	SimulateGravity();
	pVehicleObject->stepPhysics(1.0f / 60.0f);
	if (needRespawn) { RespawnVehicle(); 
	std::ofstream logFile("C:/5A/Infographie/log.txt", std::ios::app);
	logFile << "RESET \n";
	logFile.close();
	}

	pxScene->simulate(1.0f / 60.0f); // 60 FPS
	pxScene->fetchResults(true);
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

void PhysXManager::CleanupPhysics(bool /*interactive*/) {

	staticObjects.clear();
	dynamicObjects.clear();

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

void PhysXManager::AddDynamicObject(PhysXDynamicObject* _dynamicObjects) {
	if (_dynamicObjects != nullptr) {
		dynamicObjects.push_back(_dynamicObjects);
	}
}

void PhysXManager::AddStaticObject(PhysXStaticObject* _staticObjects) {
	if (_staticObjects != nullptr) {
		staticObjects.push_back(_staticObjects);
	}
}

void PhysXManager::SimulateGravity() {
	if (MoteurWindows::GetInstance().GetPlanet()->GetGravityCenter() != nullptr) {

		const int nbActors = pxScene->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC);
		PxActor** buffer = new PxActor * [nbActors];

		pxScene->getActors(PxActorTypeFlag::eRIGID_DYNAMIC, buffer, nbActors);
		float massCenter = MoteurWindows::GetInstance().GetPlanet()->GetGravityCenter()->GetRigidDynamic()->getMass();

		for (auto& dynamicObject : dynamicObjects) {
			PxVec3 vecOriginToObject = (MoteurWindows::GetInstance().GetPlanet()->GetGravityCenter()->GetRigidDynamic()->getGlobalPose().p - dynamicObject->GetRigidDynamic()->getGlobalPose().p);
			float distance = vecOriginToObject.magnitudeSquared();

			if (distance > 0) { // On ne veut pas que al force s'applique au centre de gravité lui-même
				float norm = massCenter * dynamicObject->GetRigidDynamic()->getMass() * GRAVITY_VALUE;
				auto gravityForce = vecOriginToObject.getNormalized() * norm / distance;
				dynamicObject->GetRigidDynamic()->addForce(gravityForce);
			}
		}
	}
}

void PhysXManager::RespawnVehicle() {
	pVehicleObject->GetVehicle()->destroy();
	pVehicleObject->initVehicle();
	pVehicleObject->GetVehicle()->mEngineDriveState.gearboxState.currentGear = 1; 	// On repart en vitesse 1
	pVehicleObject->GetVehicle()->mEngineDriveState.gearboxState.targetGear = 1;

	Chronometer::GetInstance().Stop();
	Chronometer::GetInstance().Start();

	needRespawn = false;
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

PxTriangleMesh* PhysXManager::CookMeshToShape(ChargeurOBJ chargeur) {
	// Préparer les sommets et les indices
	std::vector<PxVec3> vertices;
	vertices.reserve(chargeur.GetNombreSommets());
	for (size_t i = 0; i < chargeur.GetNombreSommets(); ++i) {
		XMFLOAT3 pos = chargeur.GetPosition(i);
		vertices.emplace_back(PxVec3(pos.x, pos.y, pos.z));
	}

	const int* indices = static_cast<const int*>(chargeur.GetIndexData());
	size_t indexCount = chargeur.GetNombreIndex();

	// Décrire le mesh pour PhysX

	PxTriangleMeshDesc meshDesc;
	meshDesc.points.count = static_cast<uint32_t>(vertices.size());
	meshDesc.points.stride = sizeof(PxVec3);
	meshDesc.points.data = vertices.data();

	meshDesc.triangles.count = static_cast<uint32_t>(indexCount / 3);
	meshDesc.triangles.stride = 3 * sizeof(int);
	meshDesc.triangles.data = indices;

	PxTolerancesScale scaleCooking;
	PxCookingParams params(scaleCooking);

	PxDefaultMemoryOutputStream writeBuffer;
	//PxTriangleMeshCookingResult::Enum result = PxTriangleMeshCookingResult::eSUCCESS;
	bool status = PxCookTriangleMesh(params, meshDesc, writeBuffer);
	if (!status)
		return NULL;

	PxDefaultMemoryInputData readBuffer(writeBuffer.getData(), writeBuffer.getSize());
	PxTriangleMesh* triangleMesh = PhysXManager::GetInstance().GetPhysics()->createTriangleMesh(readBuffer);

	if (!triangleMesh)
	{
		std::cerr << "Erreur lors de la création du triangle mesh." << std::endl;
		return false;
	}

	return triangleMesh;
}