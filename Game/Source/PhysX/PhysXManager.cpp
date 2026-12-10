#include "stdafx.h"
#include "PhysX/PhysXManager.h"

#include "Camera/CameraManager.h"
#include "Camera/CameraType.h"
#include "GameObject/ObjectType.h"
#include "GameObject/Vehicle/Vehicle.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "PhysX/PlanetFilterShader.h"
#include "Resources/ILoader.h"
#include "Resources/OBJLoader.h"
#include "Space/PlanetManager.h"
#include "Space/SpaceManager.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <system_error>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace
{
	// Cache de cooking lu en entier (vide si absent). std::filesystem gère les chemins Unicode de %LOCALAPPDATA%,
	// contrairement à PxDefaultFileInputData (char*).
	std::vector<PxU8> ReadCookedCache(const std::filesystem::path& cacheFile)
	{
		std::error_code ec;
		const auto size = std::filesystem::file_size(cacheFile, ec);
		if (ec || size == 0) {
			return {};
		}
		std::vector<PxU8> data(static_cast<size_t>(size));
		std::ifstream file(cacheFile, std::ios::binary);
		file.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()));
		if (!file) {
			data.clear();
		}
		return data;
	}

	// Cache optionnel : si l'écriture échoue, le mesh sera simplement recuisiné au prochain lancement
	void WriteCookedCache(const std::filesystem::path& cacheFile, const PxDefaultMemoryOutputStream& cooked)
	{
		std::ofstream file(cacheFile, std::ios::binary | std::ios::trunc);
		file.write(reinterpret_cast<const char*>(cooked.getData()), static_cast<std::streamsize>(cooked.getSize()));
	}
}

namespace RocketRace
{
	PhysXManager::~PhysXManager()
	{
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
	}

	void PhysXManager::InitPhysics() {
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
		sceneDesc.simulationEventCallback = contactListener.get();
		sceneDesc.contactModifyCallback = contactListener.get();

		pxScene = pxPhysics->createScene(sceneDesc);
		PxPvdSceneClient* pvdClient = pxScene->getScenePvdClient();
		if (pvdClient)
		{
			pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
			pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
			pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
		}
		pxMaterial = pxPhysics->createMaterial(0.5f, 0.5f, 0.1f);
	}

	void PhysXManager::StepPhysics() {

		SpaceManager::GetInstance().SimulateGravity();
		VehicleManager::GetInstance().GetVehicle()->StepPhysics(TIME_STEP_FACTOR * FRAME_INTERVAL);

		pxScene->simulate(TIME_STEP_FACTOR * FRAME_INTERVAL);
		pxScene->fetchResults(true);

		// Triggers ramassés pendant simulate() : détruits seulement maintenant, PhysX n'utilise plus leurs acteurs
		PlanetManager::GetInstance().GetBiomeWarm()->GetVisTriggersToDelete().clear();
		PlanetManager::GetInstance().GetBiomeCold()->GetVisTriggersToDelete().clear();
	}

	// ==================================================================================================================================================== //
	// ======================================================================== UTILS ===================================================================== //
	// ==================================================================================================================================================== //

	bool PhysXManager::IsActorInAreaVehicle(PxRigidActor* actor) const {

		if (isPhysXDisabled) { return false; }

		if (actor == nullptr) { return false; }

		PxShape* shape = nullptr;
		actor->getShapes(&shape, 1);
		if (shape && shape->getSimulationFilterData().word0 == ToIndex(ObjectType::GoalCow)) { return true; }

		const bool isHighCam = CameraManager::GetInstance().GetCurrentCameraType() == CameraType::Free || CameraManager::GetInstance().GetCurrentCameraType() == CameraType::Level;

		// ==================== Vehicle ==================== //
		const PxVec3 vehiclePosition = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic()->getGlobalPose().p;
		const PxBounds3 bounds = actor->getWorldBounds(); // On récupère la bounding box de l'actor

		const PxVec3 closestPointVehicle(
			PxClamp(vehiclePosition.x, bounds.minimum.x, bounds.maximum.x),
			PxClamp(vehiclePosition.y, bounds.minimum.y, bounds.maximum.y),
			PxClamp(vehiclePosition.z, bounds.minimum.z, bounds.maximum.z)
		);

		const float distanceSquaredVehicle = (vehiclePosition - closestPointVehicle).magnitudeSquared();
		float distanceSquaredCamera = 1000.0f;

		if (!isHighCam)
		{
			const PxVec3 cameraPosition = CameraManager::GetInstance().GetCurrentVehicleCamera()->GetTransformCamera().p;

			const PxVec3 closestPointCamera(
				PxClamp(cameraPosition.x, bounds.minimum.x, bounds.maximum.x),
				PxClamp(cameraPosition.y, bounds.minimum.y, bounds.maximum.y),
				PxClamp(cameraPosition.z, bounds.minimum.z, bounds.maximum.z)
			);

			distanceSquaredCamera = (cameraPosition - closestPointCamera).magnitudeSquared();
		}

		if (distanceSquaredVehicle <= (5.0f) * (5.0f) || 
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

	PhysicsBody PhysXManager::CreateBoxRigidDynamic(PxTransform transform, PxVec3 size, float density, ObjectType objectType) {
		const PxBoxGeometry boxGeometry(size.x, size.y, size.z);
		PxRigidDynamic* boxRigidDynamic = PxCreateDynamic(*PhysXManager::GetInstance().GetPhysics(), transform, boxGeometry, *PhysXManager::GetInstance().GetMaterial(), density);
		if (boxRigidDynamic) {
			PxShape* shape = nullptr;
			boxRigidDynamic->getShapes(&shape, 1);
			shape->setSimulationFilterData(PxFilterData(ToIndex(objectType), 0, 0, 0));
			shape->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE, true);
			shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
		}
		return PhysicsBody(boxRigidDynamic);
	}

	PhysicsBody PhysXManager::CreateBoxRigidStatic(PxTransform transform, PxVec3 size, bool isTrigger, ObjectType objectType) {
		const PxBoxGeometry boxGeometry(PxVec3(size.x, size.y, size.z));
		PxRigidStatic* boxRigidStatic = PxCreateStatic(*PhysXManager::GetInstance().GetPhysics(), transform, boxGeometry, *PhysXManager::GetInstance().GetMaterial());

		if (boxRigidStatic) {
			PxShape* shape = nullptr;
			boxRigidStatic->getShapes(&shape, 1);

			PxShapeFlags flags = shape->getFlags();

			if (!isTrigger) {
				PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.0f, 1.0f); // bouncy material for collisions afjust last coordinate for less bounciness
				wallMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
				shape->setMaterials(&wallMaterial, 1);
				wallMaterial->release();

				flags |= PxShapeFlag::eSCENE_QUERY_SHAPE;
				flags |= PxShapeFlag::eSIMULATION_SHAPE;
				flags &= ~PxShapeFlag::eTRIGGER_SHAPE;
			}
			else {
				flags &= ~PxShapeFlag::eSCENE_QUERY_SHAPE;
				flags &= ~PxShapeFlag::eSIMULATION_SHAPE;
				flags |= PxShapeFlag::eTRIGGER_SHAPE;

			}
			shape->setFlags(flags);

			PxFilterData boxRigidStaticFilterData;
			boxRigidStaticFilterData.word0 = ToIndex(objectType);
			shape->setSimulationFilterData(boxRigidStaticFilterData);
		}
		return PhysicsBody(boxRigidStatic);
	}

	// ==================================================================================================================================================== //
	// ================================================================== SPHERE CREATION ================================================================= //
	// ==================================================================================================================================================== //

	PhysicsBody PhysXManager::CreateSphereRigidDynamic(PxTransform transform, float radius, ObjectType objectType) {
		PxRigidDynamic* sphereRigidDynamic = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(transform);
		if (sphereRigidDynamic) {
			PxShape* shapeSphereRigidDynamic = PhysXManager::GetInstance().GetPhysics()->createShape(PxSphereGeometry(radius), *PhysXManager::GetInstance().GetMaterial());
			if (shapeSphereRigidDynamic) {
				PxFilterData sphereRigidDynamicFilterData;
				sphereRigidDynamicFilterData.word0 = ToIndex(objectType);
				shapeSphereRigidDynamic->setSimulationFilterData(sphereRigidDynamicFilterData);
				sphereRigidDynamic->attachShape(*shapeSphereRigidDynamic);
				shapeSphereRigidDynamic->release();
			}
		}
		return PhysicsBody(sphereRigidDynamic);
	}

	PhysicsBody PhysXManager::CreateSphereRigidStatic(PxTransform transform, float radius, ObjectType objectType) {
		PxRigidStatic* sphereRigidStatic = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
		if (sphereRigidStatic) {
			PxShape* shapeSphereRigidStatic = PhysXManager::GetInstance().GetPhysics()->createShape(PxSphereGeometry(radius), *PhysXManager::GetInstance().GetMaterial());
			if (shapeSphereRigidStatic) {
				PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); // bouncy material for collisions afjust last coordinate for less bounciness
				//wallMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
				shapeSphereRigidStatic->setMaterials(&wallMaterial, 1);
				wallMaterial->release();

				PxFilterData sphereRigidStaticFilterData;
				sphereRigidStaticFilterData.word0 = ToIndex(objectType);
				shapeSphereRigidStatic->setSimulationFilterData(sphereRigidStaticFilterData);
				sphereRigidStatic->attachShape(*shapeSphereRigidStatic);
				shapeSphereRigidStatic->release();
			}
		}
		return PhysicsBody (sphereRigidStatic);
	}

	// ==================================================================================================================================================== //
	// ================================================================= COOKING CREATION ================================================================= //
	// ==================================================================================================================================================== //

	PhysicsBody PhysXManager::CreateDynamicWithCooking(PxTransform transform, std::string fileName, std::string filePath, ObjectType objectType) {

		PxTriangleMesh* triangleMesh = CookedTriangleMesh(fileName, filePath);

		if (!triangleMesh) {
			std::cerr << "Failed to create or load triangle mesh." << std::endl;
			return PhysicsBody();
		}

		// Create a static actor with the triangle mesh
		PxRigidDynamic* rigidCookedDynamic = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(transform);
		if (rigidCookedDynamic) {
			const PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f), PxQuat(PxIdentity)); // scaling
			const PxTriangleMeshGeometry geom(triangleMesh, scaleObjPhysX);
			PxShape* shapeRigidCookedDynamic = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

			if (shapeRigidCookedDynamic) {
				PxFilterData rigidStaticFilterData;
				rigidStaticFilterData.word0 = ToIndex(objectType);
				shapeRigidCookedDynamic->setSimulationFilterData(rigidStaticFilterData);
				rigidCookedDynamic->attachShape(*shapeRigidCookedDynamic);
				shapeRigidCookedDynamic->release();
			}
		}
		return PhysicsBody(rigidCookedDynamic);
	}

	PhysicsBody PhysXManager::CreateStaticWithCooking(PxTransform transform, std::string fileName, std::string filePath, float diffScale, bool isSceneQueryNeeded, ObjectType objectType) {
		PxTriangleMesh* triangleMesh = CookedTriangleMesh(fileName, filePath);

		if (!triangleMesh) {
			std::cerr << "Failed to create or load triangle mesh." << std::endl;
			return PhysicsBody();
		}

		// Create a static actor with the triangle mesh
		PxRigidStatic* rigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
		if (rigidCookedStatic) {
			const PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale, RADIUS_PLANET + diffScale), PxQuat(PxIdentity)); // scaling
			const PxTriangleMeshGeometry geom(triangleMesh, scaleObjPhysX);
			PxShape* shapeRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

			if (shapeRigidCookedStatic) {

				PxMaterial* wallMaterial = PhysXManager::GetInstance().GetPhysics()->createMaterial(0.5f, 0.5f, 0.0f); // bouncy material for collisions adjust last coordinate for less bounciness
				wallMaterial->setRestitutionCombineMode(PxCombineMode::eMAX);
				shapeRigidCookedStatic->setMaterials(&wallMaterial, 1);
				wallMaterial->release();

				PxShapeFlags flags = shapeRigidCookedStatic->getFlags();
				if (!isSceneQueryNeeded) {
					flags &= ~PxShapeFlag::eSCENE_QUERY_SHAPE;
				}
				else {
					flags |= PxShapeFlag::eSCENE_QUERY_SHAPE;
				}

				shapeRigidCookedStatic->setFlags(flags);

				PxFilterData rigidStaticFilterData;
				rigidStaticFilterData.word0 = ToIndex(objectType);
				shapeRigidCookedStatic->setSimulationFilterData(rigidStaticFilterData);
				rigidCookedStatic->attachShape(*shapeRigidCookedStatic);
				shapeRigidCookedStatic->release();
			}
		}
		return PhysicsBody(rigidCookedStatic);
	}

	// ==================================================================================================================================================== //
	// =================================================================== MESH CREATION ================================================================== //
	// ==================================================================================================================================================== //

	PxTriangleMesh* PhysXManager::CookedTriangleMesh(const std::string& fileName, const std::string& filePath) {
		const std::filesystem::path cacheFile = CachePath(filePath + fileName, "_Cooked.bin");
		std::vector<PxU8> cooked = ReadCookedCache(cacheFile);

		if (cooked.empty()) {
			OBJLoader loader;
			loader.Load(LoadParams{ fileName, filePath, false, false }, true);

			// Prepare vertices and indices
			std::vector<PxVec3> vertices;
			vertices.reserve(loader.GetVertexCount());
			for (size_t i = 0; i < loader.GetVertexCount(); ++i) {
				const XMFLOAT3 pos = loader.GetPosition(i);
				vertices.emplace_back(PxVec3(-pos.x, pos.y, pos.z));
			}

			// Describe the mesh
			PxTriangleMeshDesc meshDesc;
			meshDesc.points.count = static_cast<uint32_t>(vertices.size());
			meshDesc.points.stride = sizeof(PxVec3);
			meshDesc.points.data = vertices.data();

			meshDesc.triangles.count = static_cast<uint32_t>(loader.GetIndexCount() / 3);
			meshDesc.triangles.stride = 3 * sizeof(int);
			meshDesc.triangles.data = loader.GetIndexData();

			const PxTolerancesScale scaleCooking;
			PxCookingParams params(scaleCooking);
			params.meshPreprocessParams |= PxMeshPreprocessingFlag::eWELD_VERTICES;

			PxDefaultMemoryOutputStream stream;
			if (!PxCookTriangleMesh(params, meshDesc, stream)) {
				std::cerr << "Failed to cook triangle mesh: " << fileName << std::endl;
				return nullptr;
			}
			WriteCookedCache(cacheFile, stream);
			cooked.assign(stream.getData(), stream.getData() + stream.getSize());
		}

		PxDefaultMemoryInputData input(cooked.data(), static_cast<PxU32>(cooked.size()));
		return pxPhysics->createTriangleMesh(input);
	}

	// ==================================================================================================================================================== //
	// =================================================================== HULL CREATION ================================================================== //
	// ==================================================================================================================================================== //

	PhysicsBody PhysXManager::CreateStaticHullWithCooking(PxTransform transform, std::string fileName, std::string filePath, bool isSceneQueryNeeded, ObjectType objectType) {

		PxConvexMesh* convexMesh = CookedConvexMesh(fileName, filePath);

		if (!convexMesh) {
			std::cerr << "Failed to create or load triangle mesh." << std::endl;
			return PhysicsBody();
		}

		// Create a static actor with the triangle mesh
		PxRigidStatic* rigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transform);
		if (rigidCookedStatic) {
			const PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f), PxQuat(PxIdentity)); // scaling
			const PxConvexMeshGeometry geom(convexMesh, scaleObjPhysX);
			PxShape* shapeRigidCookedStatic = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());

			if (shapeRigidCookedStatic) {
				PxShapeFlags flags = shapeRigidCookedStatic->getFlags();
				if (!isSceneQueryNeeded) {
					flags &= ~PxShapeFlag::eSCENE_QUERY_SHAPE;
				}
				else {
					flags |= PxShapeFlag::eSCENE_QUERY_SHAPE;
				}
				if (objectType == ObjectType::IceIn || objectType == ObjectType::IceOut) {
					flags &= ~PxShapeFlag::eTRIGGER_SHAPE;
					flags |= PxShapeFlag::eSIMULATION_SHAPE;
				}
				shapeRigidCookedStatic->setFlags(flags);

				PxFilterData rigidStaticFilterData;
				rigidStaticFilterData.word0 = ToIndex(objectType);
				shapeRigidCookedStatic->setSimulationFilterData(rigidStaticFilterData);
				rigidCookedStatic->attachShape(*shapeRigidCookedStatic);
				shapeRigidCookedStatic->release();
			}
		}
		return PhysicsBody(rigidCookedStatic);

	}

	PxConvexMesh* PhysXManager::CookedConvexMesh(const std::string& fileName, const std::string& filePath) {
		const std::filesystem::path cacheFile = CachePath(filePath + fileName, "_Cooked.bin");
		std::vector<PxU8> cooked = ReadCookedCache(cacheFile);

		if (cooked.empty()) {
			OBJLoader loader;
			loader.Load(LoadParams{ fileName, filePath, false, false }, true);

			// Prepare vertices
			std::vector<PxVec3> vertices;
			vertices.reserve(loader.GetVertexCount());
			for (size_t i = 0; i < loader.GetVertexCount(); ++i) {
				const XMFLOAT3 pos = loader.GetPosition(i);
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

			PxDefaultMemoryOutputStream stream;
			if (!PxCookConvexMesh(params, convexDesc, stream)) {
				std::cerr << "Failed to cook convex hull: " << fileName << std::endl;
				return nullptr;
			}
			WriteCookedCache(cacheFile, stream);
			cooked.assign(stream.getData(), stream.getData() + stream.getSize());
		}

		PxDefaultMemoryInputData input(cooked.data(), static_cast<PxU32>(cooked.size()));
		return pxPhysics->createConvexMesh(input);
	}
} // namespace RocketRace
