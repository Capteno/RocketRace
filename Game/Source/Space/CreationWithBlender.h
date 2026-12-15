#pragma once

#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "MeshObject/Mesh.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <string>

namespace RocketRace
{
	// Crée les objets du décor (mesh + collision PhysX) à partir des positions exportées de Blender
	namespace CreationWithBlender
	{
		std::unique_ptr<GameObject> CreateGlobalCollidersCooked(const Mesh& mesh, std::string fileName, std::string filePath, ObjectType objectType, bool isSceneQueryNeeded);

		std::unique_ptr<GameObject> CreateBiomeCollidersCooked(const Mesh& mesh, std::string fileName, std::string filePath, float diffScale, ObjectType objectType, bool isSceneQueryNeeded, bool isActiveAtStart);
		std::unique_ptr<GameObject> CreateBiomeCollidersCookedWithQuat(const Mesh& mesh, std::string fileName, std::string filePath, physx::PxQuat quat, float addToRadius, ObjectType objectType, bool isActiveAtStart);
		std::unique_ptr<GameObject> CreateBiomeCollidersCookedWithTransform(const Mesh& mesh, std::string fileName, std::string filePath, physx::PxTransform transform, ObjectType objectType, bool isActiveAtStart);

		std::unique_ptr<GameObject> CreateBiomeCollidersRectWithQuat(const Mesh& mesh, physx::PxVec3 size, physx::PxQuat quat, physx::PxReal restitution, float addToRadius, ObjectType objectType, bool isActiveAtStart, bool hasRandomRotation);
		std::unique_ptr<GameObject> CreateBiomeCollidersRectWithTransform(const Mesh& mesh, physx::PxTransform transform, physx::PxVec3 size, float restitution, ObjectType objectType, bool isActiveAtStart);

		std::unique_ptr<Drawable> CreateBackdrop(const Mesh& mesh, physx::PxVec3 pos);
	}
} // namespace RocketRace
