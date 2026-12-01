#pragma once

#include "Ressource/ChargeurOBJ.h"
#include "GameObject/TypeObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/DirectXMeshObject.h"

using namespace PM3D;

class CreationWithBlender
{
public:
	static StaticMeshObject* CreateGlobalCollidersCooked(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isSceneQueryNeeded);

	static StaticMeshObject* CreateBiomeCollidersCooked(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, float diffScale, STypeObject::Enum typeObject, bool isSceneQueryNeeded, bool isInBiomeA);
	static StaticMeshObject* CreateBiomeCollidersCookedWithQuat(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, PxQuat quat, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA);
	static StaticMeshObject* CreateBiomeCollidersCookedWithTransform(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, PxTransform transform, STypeObject::Enum typeObject, bool isInBiomeA);


	static StaticMeshObject* CreateBiomeCollidersRectWithQuat(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom);
	static StaticMeshObject* CreateBiomeCollidersRectWithTransform(ChargeurOBJ& chargeur, PxTransform transform, PxVec3 size, float restitution, STypeObject::Enum typeObject, bool isInBiomeA);

	static DirectXMeshObject* CreateBackSetBlender(ChargeurOBJ& chargeur, PxVec3 pos);
};