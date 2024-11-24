#pragma once
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/TypeObject.h"

#include "ChargeurOBJ.h"

class Biome
{
private:
    std::vector<PhysXStaticObject*> invTriggers; // Triggers invisibles
    std::vector<StaticMeshObject*> visTriggers;  // Triggers visibles
    // std::vector<Animal*> animals;
    std::vector<StaticMeshObject*> colliders;
    std::vector<DirectXMeshObject*> backSets; // Décors arrières

public:
    Biome() = default;
    ~Biome() = default;

    // Getters
    const std::vector<PhysXStaticObject*>&  GetInvTriggers() const { return invTriggers; }
    const std::vector<StaticMeshObject*>&   GetVisTriggers() const { return visTriggers; }
    //const std::vector<Animal*>&   GetAnimals() const { return animals; }
    const std::vector<StaticMeshObject*>&   GetColliders() const { return colliders; }
    const std::vector<DirectXMeshObject*>&  GetBackSets() const { return backSets; }

	void InitBiomeCold();
	void InitBiomeWarm();

    void InitTriggBiomeWarmToCold();
    void InitTriggBiomeColdToWarm();

    void InitMountaignsBiomeWarm();
    void InitMountaignsBiomeCold();

    void InitTreesBiomeWarm();

    void InitBarriersBiomeWarm();

    void InitBoostsBiomeWarm();
    void InitBoostsBiomeCold();

    void CreateCollidersCookedBlender(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isInBiomeA);
    void CreateCollidersPhysXBlender(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom);
    void CreateBoost(PxTransform transform, bool isInBiomeA);

	void SimulateGravity();

    void RemoveAllActorsFromPhysXScene();
    void AddDynamicsActorsToPhysXScene();

    void UpdateStaticActorsFromPhysXScene();
    void RemoveStaticActorsFromPhysXScene();
    void AddStaticActorsToPhysXScene();

	void Update();

	void Anime(float tempsEcoule);

	void Draw();
    void DrawShadowMap();

    void Cleanup();




    // =>
    void RemoveInvTrigger(PxActor* object);
    void RemoveVisTrigger(PxActor* object);
};
