#pragma once
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/TypeObject.h"

#include "ChargeurOBJ.h"

class Biome
{
private:
    std::vector<PhysXStaticObject*> invTriggers;    // Triggers invisibles
    std::vector<StaticMeshObject*>  visTriggers;    // Triggers visibles
    std::vector<DynamicMeshObject*> animals;
    std::vector<StaticMeshObject*>  colliders;      // Obstacles
    std::vector<DirectXMeshObject*> backSets;       // Décors arrières

public:
    Biome() = default;
    ~Biome() = default;

    // Getters
    const std::vector<PhysXStaticObject*>&  GetInvTriggers() const { return invTriggers; }
    const std::vector<StaticMeshObject*>&   GetVisTriggers() const { return visTriggers; }
    const std::vector<DynamicMeshObject*>&  GetAnimals()     const { return animals; }
    const std::vector<StaticMeshObject*>&   GetColliders()   const { return colliders; }
    const std::vector<DirectXMeshObject*>&  GetBackSets()    const { return backSets; }

	void InitBiomeCold();
	void InitBiomeWarm();

    void InitTriggBiomeWarmToCold();
    void InitTriggBiomeColdToWarm();

    void InitMountainsBiomeWarm();
    void InitMountainsBiomeCold();

    void InitLavaBiomeWarm();
    void InitWaterZonesBiomeWarm();

    void InitTreesBiomeWarm();
    void InitTreesBiomeCold();

    void InitHerbeBiomeWarm();

    void InitHaybalesBiomeWarm();
    void InitInclinesBiomeWarm();
    void InitBarriersBiomeWarm();

    void InitBoostsBiomeWarm();
    void InitBoostsBiomeCold();

    void InitHousesBiomeWarm();
    void InitHousesBiomeCold();

    void InitCowsBiomeWarm();

    //void CreateInvTriggerPhysXBlender();
    //void CreateVisTriggerPhysXBlender();

    void CreateCollidersCookedBlender(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isInBiomeA);                                                        // Ici on prends la forme cooké
    void CreateCollidersPhysXBlenderWithQuat(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom);   // Ici on fait nous mêmes la forme avec une box
    void CreateCollidersPhysXBlenderWithTransform(ChargeurOBJ& chargeur, PxTransform transform, PxVec3 size, float restitution, STypeObject::Enum typeObject, bool isInBiomeA);

    void CreateBackSetBlender(ChargeurOBJ& chargeur, PxVec3 po);

    void CreateCow(PxQuat quat);
    void CreateBoost(PxTransform transform, bool isInBiomeA);
    void CreateRandomHerbe();

	void SimulateGravity();

    void RemoveAllActorsFromPhysXScene();
    void AddDynamicsActorsToPhysXScene();

    void UpdateStaticActorsFromPhysXScene();
    void RemoveStaticActorsFromPhysXScene();
    void AddStaticActorsToPhysXScene();

	void Update();

	void Anime(float tempsEcoule);

	void Draw();
    void DrawShadowMap(STypeLight::Enum typeLight);

    void Cleanup();




    // =>
    void RemoveInvTrigger(PxActor* object);
    void RemoveVisTrigger(PxActor* object);
};
