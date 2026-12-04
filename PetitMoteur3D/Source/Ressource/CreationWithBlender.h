#pragma once

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/TypeObject.h"
#include "Ressource/ChargeurOBJ.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <string>

namespace PM3D
{
	class CreationWithBlender
	{
	public:
		static std::unique_ptr<StaticMeshObject> CreateGlobalCollidersCooked(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isSceneQueryNeeded);

		static std::unique_ptr<StaticMeshObject> CreateBiomeCollidersCooked(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, float diffScale, STypeObject::Enum typeObject, bool isSceneQueryNeeded, bool isInBiomeA);
		static std::unique_ptr<StaticMeshObject> CreateBiomeCollidersCookedWithQuat(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, physx::PxQuat quat, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA);
		static std::unique_ptr<StaticMeshObject> CreateBiomeCollidersCookedWithTransform(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, physx::PxTransform transform, STypeObject::Enum typeObject, bool isInBiomeA);

		static std::unique_ptr<StaticMeshObject> CreateBiomeCollidersRectWithQuat(ChargeurOBJ& chargeur, physx::PxVec3 size, physx::PxQuat quat, physx::PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom);
		static std::unique_ptr<StaticMeshObject> CreateBiomeCollidersRectWithTransform(ChargeurOBJ& chargeur, physx::PxTransform transform, physx::PxVec3 size, float restitution, STypeObject::Enum typeObject, bool isInBiomeA);

		static std::unique_ptr<DirectXMeshObject> CreateBackSetBlender(ChargeurOBJ& chargeur, physx::PxVec3 pos);
	};
} // namespace PM3D
