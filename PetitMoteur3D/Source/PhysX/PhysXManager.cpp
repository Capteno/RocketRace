#include "stdafx.h"
#include "PhysX/PhysXManager.h"

#include "Camera/CameraManager.h"
#include "Camera/CameraType.h"
#include "GameObject/TypeObject.h"
#include "GameObject/Vehicle/Vehicle.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "PhysX/PlanetFilterShader.h"
#include "Ressource/Chargeur.h"
#include "Ressource/ChargeurOBJ.h"
#include "Space/PlanetManager.h"
#include "Space/SpaceManager.h"
#include "Utils/Constantes.h"

#include <PxPhysicsAPI.h>

#include <cstdio>
#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace PM3D
{
	PhysXManager::~PhysXManager() {}

	void PhysXManager::InitPhysics(bool /*interactive*/) {
		pxFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, pxAllocator, pxErrorCallback);
		pxPvd = PxCreatePvd(*pxFoundation);
		PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate("127.0.0.1", 5425, 10);
		pxPvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
		pxPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *pxFoundation, PxTolerancesScale(), true, pxPvd);

		PxSceneDesc sceneDesc(pxPhysics->getTolerancesScale());
		sceneDesc.gravity = PxVec3(0.0f, 0.0f, 0.0f);

		pxDispatcher = PxDefaultCpuDispatcherCreate(1); // A un moment la valeur 1 était à 2
		sceneDesc.cpuDispatcher = pxDispatcher;
		sceneDesc.filterShader = PlanetFilterShader;
		//sceneDesc.filterShader = PxDefaultSimulationFilterShader;
		sceneDesc.simulationEventCallback = myCallback.get();
		sceneDesc.contactModifyCallback = myCallback.get();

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
		VehicleManager::GetInstance().GetVehicle()->stepPhysics(TIME_STEP_FACTOR * ECART_TEMPS);

		pxScene->simulate(TIME_STEP_FACTOR * ECART_TEMPS);
		pxScene->fetchResults(true);

		// Triggers ramassés pendant simulate() : détruits seulement maintenant, PhysX n'utilise plus leurs acteurs
		PlanetManager::GetInstance().GetBiomeWarm()->GetVisTriggersToDelete().clear();
		PlanetManager::GetInstance().GetBiomeCold()->GetVisTriggersToDelete().clear();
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

	// ==================================================================================================================================================== //
	// ======================================================================== UTILS ===================================================================== //
	// ==================================================================================================================================================== //

	bool PhysXManager::isActorInAreaVehicule(PxRigidActor* actor) const {

		if (PhysXDisabled) { return false; }

		if (actor == nullptr) { return false; }

		PxShape* pShape = nullptr;
		actor->getShapes(&pShape, 1);
		if (pShape && pShape->getSimulationFilterData().word0 == STypeObject::eTriggerGoalVache) { return true; }

		const bool isHighCam = CameraManager::GetInstance().GetCurrentCameraType() == FREE || CameraManager::GetInstance().GetCurrentCameraType() == LEVEL;

		// ==================== Vehicle ==================== //
		const PxVec3 vehiculePosition = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;
		const PxBounds3 bounds = actor->getWorldBounds(); // On récupère la bounding box de l'actor

		const PxVec3 closestPointVehicule(
			PxClamp(vehiculePosition.x, bounds.minimum.x, bounds.maximum.x),
			PxClamp(vehiculePosition.y, bounds.minimum.y, bounds.maximum.y),
			PxClamp(vehiculePosition.z, bounds.minimum.z, bounds.maximum.z)
		);

		const float distanceSquaredVehicule = (vehiculePosition - closestPointVehicule).magnitudeSquared();
		float distanceSquaredCamera = 1000.0f;

		if (!isHighCam)
		{
			const PxVec3 cameraPosition = CameraManager::GetInstance().GetCurrentVehiculeCamera()->GetTransformCamera().p;

			const PxVec3 closestPointCamera(
				PxClamp(cameraPosition.x, bounds.minimum.x, bounds.maximum.x),
				PxClamp(cameraPosition.y, bounds.minimum.y, bounds.maximum.y),
				PxClamp(cameraPosition.z, bounds.minimum.z, bounds.maximum.z)
			);

			distanceSquaredCamera = (cameraPosition - closestPointCamera).magnitudeSquared();
		}

		if (distanceSquaredVehicule <= (5.0f) * (5.0f) || 
			distanceSquaredCamera	<= (0.1f) * (0.1f)) { 
			return true; 
		}
		return false;
	}

	PxQuat PhysXManager::GetQuaternionWithPos(PxVec3 centerToPosOBJ) {
		PxVec3 rotationAxis = UP_PHYSX.cross(centerToPosOBJ);	// On calcule l'axe de rotation nécessaire pour passer de up à centerToPosOBJ
		rotationAxis.normalize();

		const float dotProduct = UP_PHYSX.dot(centerToPosOBJ);	// On calcule l'angle de rotation entre les deux vecteurs
		const float angle = PxAcos(dotProduct);					// Inverse du cosinus : arccos -> Permet de calculer l'angle lorsque l'on connaît la valeur du cosinus de cet angle

		const PxQuat rotation(angle, rotationAxis);
		return rotation;
	}

	PxVec3 PhysXManager::GetVecCenterPosOBJWithBlenderQuat(PxQuat quatBlender) {
		// Manipulation à cause des différents repère entre Blender et PhysX
		quatBlender.x = -quatBlender.x;
		const float yQuatSave = -quatBlender.y;
		quatBlender.y = -quatBlender.z;
		quatBlender.z = yQuatSave;

		PxVec3 centerToPosOBJ = quatBlender.getNormalized().rotate(UP_PHYSX);
		centerToPosOBJ.x = -centerToPosOBJ.x;

		return centerToPosOBJ;
	}

	// ==================================================================================================================================================== //
	// ==================================================================== BOX CREATION ================================================================== //
	// ==================================================================================================================================================== //

	PxRigidDynamic* PhysXManager::CreateBoxRigidDynamic(PxTransform transform, PxVec3 size, float density, STypeObject::Enum typeObject) {
		const PxBoxGeometry boxGeometry(PxVec3(size.x, size.y, size.z));
		PxRigidDynamic* pBoxRigidDynamic = PxCreateDynamic(*PhysXManager::GetInstance().GetPhysics(), transform, boxGeometry, *PhysXManager::GetInstance().GetMaterial(), density);
		if (pBoxRigidDynamic) {
			PxShape* pShape;
			pBoxRigidDynamic->getShapes(&pShape, 1);
			pShape->setSimulationFilterData(PxFilterData(typeObject, 0, 0, 0));
			pShape->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE, true);
			pShape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
		}
		return pBoxRigidDynamic;
	}

	PxRigidStatic* PhysXManager::CreateBoxRigidStatic(PxTransform transform, PxVec3 size, bool isTrigger, STypeObject::Enum typeObject) {
		const PxBoxGeometry boxGeometry(PxVec3(size.x, size.y, size.z));
		PxRigidStatic* pBoxRigidStatic = PxCreateStatic(*PhysXManager::GetInstance().GetPhysics(), transform, boxGeometry, *PhysXManager::GetInstance().GetMaterial());

		if (pBoxRigidStatic) {
			PxShape* pShape;
			pBoxRigidStatic->getShapes(&pShape, 1);

			PxShapeFlags flags = pShape->getFlags();

			if (!isTrigger) {
				PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.0f, 1.0f); // bouncy material for collisions afjust last coordinate for less bounciness
				wallMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
				pShape->setMaterials(&wallMaterial, 1);

				flags |= PxShapeFlag::eSCENE_QUERY_SHAPE;
				flags |= PxShapeFlag::eSIMULATION_SHAPE;
				flags &= ~PxShapeFlag::eTRIGGER_SHAPE;
			}
			else {
				flags &= ~PxShapeFlag::eSCENE_QUERY_SHAPE;
				flags &= ~PxShapeFlag::eSIMULATION_SHAPE;
				flags |= PxShapeFlag::eTRIGGER_SHAPE;

			}
			pShape->setFlags(flags);

			PxFilterData boxRigidStaticFilterData;
			boxRigidStaticFilterData.word0 = typeObject;
			pShape->setSimulationFilterData(boxRigidStaticFilterData);
		}
		return pBoxRigidStatic;
	}

	// ==================================================================================================================================================== //
	// ================================================================== SPHERE CREATION ================================================================= //
	// ==================================================================================================================================================== //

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

	// ==================================================================================================================================================== //
	// ================================================================= COOKING CREATION ================================================================= //
	// ==================================================================================================================================================== //

	PxRigidDynamic* PhysXManager::CreateDynamicWithCooking(PxTransform transform, std::string fileName, std::string filePath, STypeObject::Enum typeObject) {

		// Define the path to the cached cooked mesh file
		std::string savePath = filePath + fileName + "_Cooked.bin";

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
			chargeurMontagnes.Chargement(ParametresChargement{ fileName, filePath, false, false }, true);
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
			const PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f), PxQuat(PxIdentity)); // scaling
			const PxTriangleMeshGeometry geom(triangleMesh, scaleObjPhysX);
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

	PxRigidStatic* PhysXManager::CreateStaticWithCooking(PxTransform transform, std::string fileName, std::string filePath, float diffScale, bool isSceneQueryNeeded, STypeObject::Enum typeObject) {
		// Define the path to the cached cooked mesh file
		std::string savePath = filePath + fileName + "_Cooked.bin";

		PxTriangleMesh* triangleMesh = nullptr;

		// Check if the cooked mesh file exists
		std::ifstream file(savePath, std::ios::binary);
		if (file.good()) {
			triangleMesh = LoadCookedMesh(savePath);
		}
		else {
			// Cook and save the mesh
			ChargeurOBJ chargeur;
			chargeur.Chargement(ParametresChargement{ fileName, filePath, false, false }, true);
			triangleMesh = CookMeshToShape(chargeur, savePath);
			triangleMesh = LoadCookedMesh(savePath);
		}

		if (!triangleMesh) {
			std::cerr << "Failed to create or load triangle mesh." << std::endl;
			return nullptr;
		}

		// Create a static actor with the triangle mesh
		PxRigidStatic* pRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
		if (pRigidCookedStatic) {
			const PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale), PxQuat(PxIdentity)); // scaling
			const PxTriangleMeshGeometry geom(triangleMesh, scaleObjPhysX);
			PxShape* pShapeRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

			if (pShapeRigidCookedStatic) {

				PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); // bouncy material for collisions adjust last coordinate for less bounciness
				wallMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
				pShapeRigidCookedStatic->setMaterials(&wallMaterial, 1);

				PxShapeFlags flags = pShapeRigidCookedStatic->getFlags();
				if (!isSceneQueryNeeded) {
					flags &= ~PxShapeFlag::eSCENE_QUERY_SHAPE;
				}
				else {
					flags |= PxShapeFlag::eSCENE_QUERY_SHAPE;
				}

				pShapeRigidCookedStatic->setFlags(flags);

				PxFilterData rigidStaticFilterData;
				rigidStaticFilterData.word0 = typeObject;
				pShapeRigidCookedStatic->setSimulationFilterData(rigidStaticFilterData);
				pRigidCookedStatic->attachShape(*pShapeRigidCookedStatic);
				pShapeRigidCookedStatic->release();
			}
		}
		return pRigidCookedStatic;
	}

	// ==================================================================================================================================================== //
	// =================================================================== MESH CREATION ================================================================== //
	// ==================================================================================================================================================== //

	PxTriangleMesh* PhysXManager::CookMeshToShape(ChargeurOBJ chargeur, const std::string& savePath) {
		// Prepare vertices and indices
		std::vector<PxVec3> vertices;
		vertices.reserve(chargeur.GetNombreSommets());
		for (size_t i = 0; i < chargeur.GetNombreSommets(); ++i) {
			const XMFLOAT3 pos = chargeur.GetPosition(i);
			vertices.emplace_back(PxVec3(-pos.x, pos.y, pos.z));
		}

		const int* indices = static_cast<const int*>(chargeur.GetIndexData());
		const size_t indexCount = chargeur.GetNombreIndex();

		// Describe the mesh
		PxTriangleMeshDesc meshDesc;
		meshDesc.points.count = static_cast<uint32_t>(vertices.size());
		meshDesc.points.stride = sizeof(PxVec3);
		meshDesc.points.data = vertices.data();

		meshDesc.triangles.count = static_cast<uint32_t>(indexCount / 3);
		meshDesc.triangles.stride = 3 * sizeof(int);
		meshDesc.triangles.data = indices;

		const PxTolerancesScale scaleCooking;
		PxCookingParams params(scaleCooking);
		params.meshPreprocessParams |= PxMeshPreprocessingFlag::eWELD_VERTICES;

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

	// ==================================================================================================================================================== //
	// =================================================================== HULL CREATION ================================================================== //
	// ==================================================================================================================================================== //

	PxRigidStatic* PhysXManager::CreateStaticHullWithCooking(PxTransform transform, std::string fileName, std::string filePath, bool isSceneQueryNeeded, STypeObject::Enum typeObject) {

		// Define the path to the cached cooked mesh file
		std::string savePath = filePath + fileName + "_Cooked.bin";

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
			chargeur.Chargement(ParametresChargement{ fileName, filePath, false, false }, true);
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
			const PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f), PxQuat(PxIdentity)); // scaling
			const PxConvexMeshGeometry geom(convexMesh, scaleObjPhysX);
			PxShape* pShapeRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

			if (pShapeRigidCookedStatic) {
				PxShapeFlags flags = pShapeRigidCookedStatic->getFlags();
				if (!isSceneQueryNeeded) {
					flags &= ~PxShapeFlag::eSCENE_QUERY_SHAPE;
				}
				else {
					flags |= PxShapeFlag::eSCENE_QUERY_SHAPE;
				}
				if (typeObject == STypeObject::eIceIn || typeObject == STypeObject::eIceOut) {
					flags &= ~PxShapeFlag::eTRIGGER_SHAPE;
					flags |= PxShapeFlag::eSIMULATION_SHAPE;
				}
				pShapeRigidCookedStatic->setFlags(flags);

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
			const XMFLOAT3 pos = chargeur.GetPosition(i);
			vertices.emplace_back(PxVec3(-pos.x, pos.y, pos.z));
		}

		// Describe the convex hull
		PxConvexMeshDesc convexDesc;
		convexDesc.points.count = static_cast<uint32_t>(vertices.size());
		convexDesc.points.stride = sizeof(PxVec3);
		convexDesc.points.data = vertices.data();
		convexDesc.flags = PxConvexFlag::eCOMPUTE_CONVEX;

		const PxTolerancesScale scaleCooking;
		PxCookingParams params(scaleCooking);
		params.meshPreprocessParams = PxMeshPreprocessingFlag::eWELD_VERTICES;

		//params.convexMeshCookingType = PxConvexMeshCookingType::eQUICKHULL; // Use QuickHull for performance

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
} // namespace PM3D
