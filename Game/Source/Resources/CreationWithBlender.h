#pragma once

#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "Resources/OBJLoader.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <string>

namespace RocketRace
{
	class CreationWithBlender
	{
	public:
		static std::unique_ptr<GameObject> CreateGlobalCollidersCooked(OBJLoader& loader, std::string fileName, std::string filePath, ObjectType objectType, bool isSceneQueryNeeded);

		static std::unique_ptr<GameObject> CreateBiomeCollidersCooked(OBJLoader& loader, std::string fileName, std::string filePath, float diffScale, ObjectType objectType, bool isSceneQueryNeeded, bool isInBiomeA);
		static std::unique_ptr<GameObject> CreateBiomeCollidersCookedWithQuat(OBJLoader& loader, std::string fileName, std::string filePath, physx::PxQuat quat, float addToRadius, ObjectType objectType, bool isInBiomeA);
		static std::unique_ptr<GameObject> CreateBiomeCollidersCookedWithTransform(OBJLoader& loader, std::string fileName, std::string filePath, physx::PxTransform transform, ObjectType objectType, bool isInBiomeA);

		static std::unique_ptr<GameObject> CreateBiomeCollidersRectWithQuat(OBJLoader& loader, physx::PxVec3 size, physx::PxQuat quat, physx::PxReal restitution, float addToRadius, ObjectType objectType, bool isInBiomeA, bool needRotationRandom);
		static std::unique_ptr<GameObject> CreateBiomeCollidersRectWithTransform(OBJLoader& loader, physx::PxTransform transform, physx::PxVec3 size, float restitution, ObjectType objectType, bool isInBiomeA);

		static std::unique_ptr<Object3D> CreateBackSetBlender(OBJLoader& loader, physx::PxVec3 pos);
	};
} // namespace RocketRace
