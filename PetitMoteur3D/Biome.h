#pragma once
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/TypeObject.h"

#include "ChargeurOBJ.h"

#include <unordered_map>

class Biome
{
private:
    static float time;

protected:
    std::vector<PhysXStaticObject*> invTriggers;                                // Triggers invisibles
    std::vector<StaticMeshObject*>  visTriggers;                                // Triggers visibles
    std::vector<DynamicMeshObject*> animals;
    std::vector<DirectXMeshObject*> backSets;                                   // Décors arrières
    std::unordered_map<StaticMeshObject*, std::pair<int, int>>  colliders;      // Obstacles

    unsigned int nbMysterieBoxTaken = 0;


public:
    Biome() = default;
    ~Biome() = default;

    // Getters
    const std::vector<PhysXStaticObject*>&  GetInvTriggers() const { return invTriggers; }
    const std::vector<StaticMeshObject*>&   GetVisTriggers() const { return visTriggers; }
    const std::vector<DynamicMeshObject*>&  GetAnimals()     const { return animals; }
    const std::vector<DirectXMeshObject*>&  GetBackSets()    const { return backSets; }
    const std::unordered_map<StaticMeshObject*, std::pair<int, int>>& GetColliders()   const { return colliders; }

    virtual void Init() = 0;
    virtual void ReplaceAnimals() = 0;
    virtual void ReplaceBonusMalus() = 0;

    // === DANS UNE AUTRE CLASSE ? === //
    void CreateCollidersCookedBlender(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, std::pair<int, int> pairLevel, STypeObject::Enum typeObject, bool isSceneQueryNeeded, bool isInBiomeA);                                                        // Ici on prends la forme cooké
    void CreateCollidersPhysXBlenderWithQuat(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, std::pair<int,int> pairLevel, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom);   // Ici on fait nous mêmes la forme avec une box
    void CreateCollidersPhysXBlenderWithTransform(ChargeurOBJ& chargeur, PxTransform transform, PxVec3 size, std::pair<int, int> pairLevel, float restitution, STypeObject::Enum typeObject, bool isInBiomeA);
    void CreateBackSetBlender(ChargeurOBJ& chargeur, PxVec3 po);

    void InitBoosts(std::string cheminFichier);
    void InitMysteriesBox(std::string cheminFichier);
    void AddMysteriesBox(std::string cheminFichier);
    void MysterieBoxTaken() { nbMysterieBoxTaken++; }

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
    
    void CreateVisTrigger(PxQuat quat, ChargeurOBJ& chargeur, bool isinBiomeA, STypeObject::Enum typeObject);
    void RemoveVisTrigger(void* userdata);
    bool IsQuatFree(PxQuat quat);

    void Cleanup();
};
