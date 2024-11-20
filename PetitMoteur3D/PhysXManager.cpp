#include "stdafx.h"
#include "PhysXManager.h"
#include "GameObject/TypeObject.h"
#include "Constantes.h"
#include "GameObject/Vehicle.h"
#include "PlanetFilterShader.h"
#include "Chronometer.h"
#include "MoteurWindows.h"
#include "ChargeurOBJ.h" 

#include "../physx/snippets/snippetvehicle2common/enginedrivetrain/EngineDrivetrain.h"
#include "../physx/snippets/snippetvehicle2common/serialization/BaseSerialization.h"
#include "../physx/snippets/snippetvehicle2common/serialization/EngineDrivetrainSerialization.h"
#include "../physx/snippets/snippetvehicle2common/SnippetVehicleHelpers.h"

PhysXManager::~PhysXManager() {}

void PhysXManager::InitPhysics(bool interactive) {
	pxFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, pxAllocator, pxErrorCallback);
	pxPvd = PxCreatePvd(*pxFoundation);
	PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);
	pxPvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
	pxPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *pxFoundation, PxTolerancesScale(), true, pxPvd);

	PxSceneDesc sceneDesc(pxPhysics->getTolerancesScale());
	sceneDesc.gravity = PxVec3(0.0f, 0.0f, 0.0f);

	pxDispatcher = PxDefaultCpuDispatcherCreate(1); // A un moment la valeur 1 était à 2
	sceneDesc.cpuDispatcher = pxDispatcher;
	sceneDesc.filterShader = PlanetFilterShader;
	sceneDesc.simulationEventCallback = myCallback;
	
	pxScene = pxPhysics->createScene(sceneDesc);
	PxPvdSceneClient* pvdClient = pxScene->getScenePvdClient();
	if (pvdClient)
	{
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
		pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
	}
	pxMaterial = pxPhysics->createMaterial(0.5f, 0.5f, 0.6f);
}

void PhysXManager::StepPhysics(bool /*interactive*/) {

	SpaceManager::GetInstance().SimulateGravity();
	VehicleManager::GetInstance().GetVehicle()->stepPhysics(1.0f / 60.0f);

	pxScene->simulate(1.0f / 60.0f); // 60 FPS
	pxScene->fetchResults(true);
}

void PhysXManager::CleanupPhysics(bool /*interactive*/) {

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

void PhysXManager::RestartGame() {
	VehicleManager::GetInstance().GetVehicle()->cleanupVehicle();
	VehicleManager::GetInstance().GetVehicle()->initVehicle();
	VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.gearboxState.currentGear	= 1; 	// On repart en vitesse 1
	VehicleManager::GetInstance().GetVehicle()->GetVehiclePX()->mEngineDriveState.gearboxState.targetGear	= 1;

	SpaceManager::GetInstance().GetStorm()->GetRigidDynamic()->setGlobalPose(INIT_TRANSFORM_STORM);

	Chronometer::GetInstance().Stop();
	Chronometer::GetInstance().Start();

	PlanetManager::GetInstance().RestartBiomes();
}

bool PhysXManager::isActorInAreaVehicule(PxRigidActor* actor) {
	PxVec3 vehiculePosition = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;
	PxBounds3 bounds = actor->getWorldBounds(); // On récupère la bounding box de l'actor

	PxVec3 closestPoint( // On cherche le point le plus proche de la bounding box à partir de la sphère
		PxClamp(vehiculePosition.x, bounds.minimum.x, bounds.maximum.x),
		PxClamp(vehiculePosition.y, bounds.minimum.y, bounds.maximum.y),
		PxClamp(vehiculePosition.z, bounds.minimum.z, bounds.maximum.z)
	);

	float distanceSquared = (vehiculePosition - closestPoint).magnitudeSquared();

	if (distanceSquared <= (Z_DIFF_THIRD - 3) * (Z_DIFF_THIRD - 3)) { return true; }
	return false;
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

PxRigidDynamic* PhysXManager::CreateBoxRigidDynamic(PxTransform transform, float xSize, float ySize, float zSize, STypeObject::Enum typeObject) {
	PxRigidDynamic* pBoxRigidDynamic = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(transform);
	if (pBoxRigidDynamic) {
		PxShape* pShapeBoxRigidDynamic = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(xSize, ySize, zSize)), *PhysXManager::GetInstance().GetMaterial());
		if (pShapeBoxRigidDynamic) {
			PxFilterData boxRigidDynamicFilterData;
			boxRigidDynamicFilterData.word0 = typeObject;
			pShapeBoxRigidDynamic->setSimulationFilterData(boxRigidDynamicFilterData);
			pBoxRigidDynamic->attachShape(*pShapeBoxRigidDynamic);
			pShapeBoxRigidDynamic->release();
		}
	}
	return pBoxRigidDynamic;
}

PxRigidStatic* PhysXManager::CreateBoxRigidStatic(PxTransform transform, float xSize, float ySize, float zSize, STypeObject::Enum typeObject) {
	PxRigidStatic* pBoxRigidStatic = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
	if (pBoxRigidStatic) {
		PxShape* pShapeBoxRigidStatic = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(xSize, ySize, zSize)), *PhysXManager::GetInstance().GetMaterial());
		if (pShapeBoxRigidStatic) {
			PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.0f, 1.0f); // bouncy material for collisions afjust last coordinate for less bounciness
			wallMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
			pShapeBoxRigidStatic->setMaterials(&wallMaterial, 1);

			PxFilterData boxRigidStaticFilterData;
			boxRigidStaticFilterData.word0 = typeObject;
			pShapeBoxRigidStatic->setSimulationFilterData(boxRigidStaticFilterData);
			pBoxRigidStatic->attachShape(*pShapeBoxRigidStatic);
			pShapeBoxRigidStatic->release();
		}
	}
	return pBoxRigidStatic;
}

PxRigidDynamic* PhysXManager::CreateSphereRigidDynamic(PxTransform transform, float radius, STypeObject::Enum typeObject) {
	PxRigidDynamic* pSphereRigidDynamic = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(transform);
	if (pSphereRigidDynamic) {
		PxShape* pShapeSphereRigidDynamic = PhysXManager::GetInstance().GetPhysics()->createShape(PxSphereGeometry(radius), *PhysXManager::GetInstance().GetMaterial());
		if (pShapeSphereRigidDynamic) {
			PxFilterData sphereRigidDynamicFilterData;
			sphereRigidDynamicFilterData.word0 = typeObject;
			pShapeSphereRigidDynamic->setSimulationFilterData(sphereRigidDynamicFilterData);
			pSphereRigidDynamic->attachShape(*pShapeSphereRigidDynamic);
			pShapeSphereRigidDynamic->release();
		}
	}
	return pSphereRigidDynamic;
}

PxRigidStatic* PhysXManager::CreateSphereRigidStatic(PxTransform transform, float radius, STypeObject::Enum typeObject) {
	PxRigidStatic* pSphereRigidStatic = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
	if (pSphereRigidStatic) {
		PxShape* pShapeSphereRigidStatic = PhysXManager::GetInstance().GetPhysics()->createShape(PxSphereGeometry(radius), *PhysXManager::GetInstance().GetMaterial());
		if (pShapeSphereRigidStatic) {
			PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); // bouncy material for collisions afjust last coordinate for less bounciness
			//wallMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
			pShapeSphereRigidStatic->setMaterials(&wallMaterial, 1);

			PxFilterData sphereRigidStaticFilterData;
			sphereRigidStaticFilterData.word0 = typeObject;
			pShapeSphereRigidStatic->setSimulationFilterData(sphereRigidStaticFilterData);
			pSphereRigidStatic->attachShape(*pShapeSphereRigidStatic);
			pShapeSphereRigidStatic->release();
		}
	}
	return pSphereRigidStatic;
}

PxRigidDynamic* PhysXManager::CreateDynamicWithCooking(PxTransform transform, std::string fileName, std::string filePath, STypeObject::Enum typeObject) {

	// Define the path to the cached cooked mesh file
	std::string savePath = filePath + fileName + ".bin";

	PxTriangleMesh* triangleMesh = nullptr;

	// Check if the cooked mesh file exists
	std::ifstream file(savePath, std::ios::binary);
	if (file.good()) {
		// Load the cooked mesh
		triangleMesh = LoadCookedMesh(savePath);
	}
	else {
		// Cook and save the mesh
		ChargeurOBJ chargeurMontagnes;
		chargeurMontagnes.Chargement(ParametresChargement{ fileName, filePath, false, false });
		triangleMesh = CookMeshToShape(chargeurMontagnes, savePath);
		triangleMesh = LoadCookedMesh(savePath);
	}

	if (!triangleMesh) {
		std::cerr << "Failed to create or load triangle mesh." << std::endl;
		return nullptr;
	}

	// Create a static actor with the triangle mesh
	PxRigidDynamic* pRigidCookedDynamic = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(transform);
	if (pRigidCookedDynamic) {
		PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f), PxQuat(PxIdentity)); // scaling
		PxTriangleMeshGeometry geom(triangleMesh, scaleObjPhysX);
		PxShape* pShapeRigidCookedDynamic = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

		if (pShapeRigidCookedDynamic) {
			PxFilterData rigidStaticFilterData;
			rigidStaticFilterData.word0 = typeObject;
			pShapeRigidCookedDynamic->setSimulationFilterData(rigidStaticFilterData);
			pRigidCookedDynamic->attachShape(*pShapeRigidCookedDynamic);
			pShapeRigidCookedDynamic->release();
		}
	}
	return pRigidCookedDynamic;
}

PxRigidStatic* PhysXManager::CreateStaticWithCooking(PxTransform transform, std::string fileName, std::string filePath, STypeObject::Enum typeObject) {
	// Define the path to the cached cooked mesh file
	std::string savePath = filePath + fileName + ".bin";

	PxTriangleMesh* triangleMesh = nullptr;

	// Check if the cooked mesh file exists
	std::ifstream file(savePath, std::ios::binary);
	if (file.good()) {
		// Load the cooked mesh

		triangleMesh = LoadCookedMesh(savePath);
	}
	else {
		// Cook and save the mesh
		ChargeurOBJ chargeurMontagnes;
		chargeurMontagnes.Chargement(ParametresChargement{ fileName, filePath, false, false });
		triangleMesh = CookMeshToShape(chargeurMontagnes, savePath);
		triangleMesh = LoadCookedMesh(savePath);
	}

	if (!triangleMesh) {
		std::cerr << "Failed to create or load triangle mesh." << std::endl;
		return nullptr;
	}

	// Create a static actor with the triangle mesh
	PxRigidStatic* pRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
	if (pRigidCookedStatic) {
		PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f), PxQuat(PxIdentity)); // scaling
		PxTriangleMeshGeometry geom(triangleMesh, scaleObjPhysX);
		PxShape* pShapeRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

		if (pShapeRigidCookedStatic) {
			PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 1.0f); // bouncy material for collisions afjust last coordinate for less bounciness
			wallMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
			pShapeRigidCookedStatic->setMaterials(&wallMaterial, 1);
			
			PxFilterData rigidStaticFilterData;
			rigidStaticFilterData.word0 = typeObject;
			pShapeRigidCookedStatic->setSimulationFilterData(rigidStaticFilterData);
			pRigidCookedStatic->attachShape(*pShapeRigidCookedStatic);


			pShapeRigidCookedStatic->release();
		}
	}
	return pRigidCookedStatic;
}

PxTriangleMesh* PhysXManager::CookMeshToShape(ChargeurOBJ chargeur, const std::string& savePath) {
	// Prepare vertices and indices
	std::vector<PxVec3> vertices;
	vertices.reserve(chargeur.GetNombreSommets());
	for (size_t i = 0; i < chargeur.GetNombreSommets(); ++i) {
		XMFLOAT3 pos = chargeur.GetPosition(i);
		vertices.emplace_back(PxVec3(-pos.x, pos.y, pos.z));
	}

	const int* indices = static_cast<const int*>(chargeur.GetIndexData());
	size_t indexCount = chargeur.GetNombreIndex();

	// Describe the mesh
	PxTriangleMeshDesc meshDesc;
	meshDesc.points.count = static_cast<uint32_t>(vertices.size());
	meshDesc.points.stride = sizeof(PxVec3);
	meshDesc.points.data = vertices.data();

	meshDesc.triangles.count = static_cast<uint32_t>(indexCount / 3);
	meshDesc.triangles.stride = 3 * sizeof(int);
	meshDesc.triangles.data = indices;

	PxTolerancesScale scaleCooking;
	PxCookingParams params(scaleCooking);

	// Cook the mesh and save it to a file
	PxDefaultFileOutputStream outputStream(savePath.c_str());
	if (!outputStream.isValid()) {
		std::cerr << "Failed to open file for writing: " << savePath << std::endl;
		return nullptr;
	}

	if (!PxCookTriangleMesh(params, meshDesc, outputStream)) {
		std::cerr << "Failed to cook triangle mesh." << std::endl;
		return nullptr;
	}

	// Optionally, load the mesh back into memory for immediate use
	PxDefaultFileInputData inputStream(savePath.c_str());
	if (!inputStream.isValid()) {
		std::cerr << "Failed to open cooked mesh file for reading: " << savePath << std::endl;
		return nullptr;
	}

	PxTriangleMesh* triangleMesh = PhysXManager::GetInstance().GetPhysics()->createTriangleMesh(inputStream);
	if (!triangleMesh) {
		std::cerr << "Failed to create triangle mesh from cooked file: " << savePath << std::endl;
	}

	return triangleMesh;
}

PxTriangleMesh* PhysXManager::LoadCookedMesh(std::string& savePath) {
	PxDefaultFileInputData inputStream(savePath.c_str());
	if (!inputStream.isValid()) {
		std::cerr << "Failed to open file for reading: " << savePath << std::endl;
		return nullptr;
	}

	PxTriangleMesh* triangleMesh = PhysXManager::GetInstance().GetPhysics()->createTriangleMesh(inputStream);

	if (!triangleMesh) {
		std::cerr << "Failed to load triangle mesh from file: " << savePath << std::endl;
		return nullptr;
	}

	return triangleMesh;
}

PxRigidStatic* PhysXManager::CreateStaticHullWithCooking(PxTransform transform, std::string fileName, std::string filePath, STypeObject::Enum typeObject) {
		// Define the path to the cached cooked mesh file
	std::string savePath = filePath + fileName + ".bin";

	PxConvexMesh* convexMesh = nullptr;

	// Check if the cooked mesh file exists
	std::ifstream file(savePath, std::ios::binary);
	if (file.good()) {
		// Load the cooked mesh

		convexMesh = LoadCookedHull(savePath);
	}
	else {
		// Cook and save the mesh
		ChargeurOBJ chargeur;
		chargeur.Chargement(ParametresChargement{ fileName, filePath, false, false });
		convexMesh = CookHullToShape(chargeur, savePath);
		convexMesh = LoadCookedHull(savePath);
	}

	if (!convexMesh) {
		std::cerr << "Failed to create or load triangle mesh." << std::endl;
		return nullptr;
	}

	// Create a static actor with the triangle mesh
	PxRigidStatic* pRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
	if (pRigidCookedStatic) {
		PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f), PxQuat(PxIdentity)); // scaling
		PxConvexMeshGeometry geom(convexMesh, scaleObjPhysX);
		PxShape* pShapeRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

		if (pShapeRigidCookedStatic) {
			PxFilterData rigidStaticFilterData;
			rigidStaticFilterData.word0 = typeObject;
			pShapeRigidCookedStatic->setSimulationFilterData(rigidStaticFilterData);
			pRigidCookedStatic->attachShape(*pShapeRigidCookedStatic);
			pShapeRigidCookedStatic->release();
		}
	}
	return pRigidCookedStatic;

}

PxConvexMesh* PhysXManager::CookHullToShape(ChargeurOBJ chargeur, const std::string& savePath) {
	// Prepare vertices
	std::vector<PxVec3> vertices;
	vertices.reserve(chargeur.GetNombreSommets());
	for (size_t i = 0; i < chargeur.GetNombreSommets(); ++i) {
		XMFLOAT3 pos = chargeur.GetPosition(i);
		vertices.emplace_back(PxVec3(-pos.x, pos.y, pos.z));
	}

	// Describe the convex hull
	PxConvexMeshDesc convexDesc;
	convexDesc.points.count = static_cast<uint32_t>(vertices.size());
	convexDesc.points.stride = sizeof(PxVec3);
	convexDesc.points.data = vertices.data();
	convexDesc.flags = PxConvexFlag::eCOMPUTE_CONVEX;

	PxTolerancesScale scaleCooking;
	PxCookingParams params(scaleCooking);
	params.convexMeshCookingType = PxConvexMeshCookingType::eQUICKHULL; // Use QuickHull for performance

	// Cook the convex hull and save it to a file
	PxDefaultFileOutputStream outputStream(savePath.c_str());
	if (!outputStream.isValid()) {
		std::cerr << "Failed to open file for writing: " << savePath << std::endl;
		return nullptr;
	}

	if (!PxCookConvexMesh(params, convexDesc, outputStream)) {
		std::cerr << "Failed to cook convex hull." << std::endl;
		return nullptr;
	}

	// Optionally, load the convex hull back into memory for immediate use
	PxDefaultFileInputData inputStream(savePath.c_str());
	if (!inputStream.isValid()) {
		std::cerr << "Failed to open cooked convex hull file for reading: " << savePath << std::endl;
		return nullptr;
	}

	PxConvexMesh* convexMesh = PhysXManager::GetInstance().GetPhysics()->createConvexMesh(inputStream);
	if (!convexMesh) {
		std::cerr << "Failed to create convex hull from cooked file: " << savePath << std::endl;
	}

	return convexMesh;
}

PxConvexMesh* PhysXManager::LoadCookedHull(std::string& savePath) {
	PxDefaultFileInputData inputStream(savePath.c_str());
	if (!inputStream.isValid()) {
		std::cerr << "Failed to open file for reading: " << savePath << std::endl;
		return nullptr;
	}

	PxConvexMesh* convexMesh = PhysXManager::GetInstance().GetPhysics()->createConvexMesh(inputStream);

	if (!convexMesh) {
		std::cerr << "Failed to load convex hull from file: " << savePath << std::endl;
		return nullptr;
	}

	return convexMesh;
}