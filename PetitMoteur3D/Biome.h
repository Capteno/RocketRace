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

    void EraseAllBoostsMysteries();
    void EraseAllMysteries();
    void EraseAllBoosts();

    void InitBoosts(std::string cheminFichier, STypeObject::Enum typeObject, bool isInBiomeA);
    void InitMysteriesBox(std::string cheminFichier, bool isInBiomeA);
    void AddMysteriesBox(std::string cheminFichier, bool isInBiomeA);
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
