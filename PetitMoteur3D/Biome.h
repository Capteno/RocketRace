#pragma once
#include "GameObject/PhysXStaticObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/TypeObject.h"

#include "ChargeurOBJ.h"

class Biome
{
protected:
    std::vector<PhysXStaticObject*> invTriggers;    // Triggers invisibles
    std::vector<StaticMeshObject*>  visTriggers;    // Triggers visibles
    std::vector<DynamicMeshObject*> animals;
    std::vector<StaticMeshObject*>  colliders;      // Obstacles
    std::vector<DirectXMeshObject*> backSets;       // Décors arrières

    unsigned int nbMysterieBoxTaken = 0;

public:
    Biome() = default;
    ~Biome() = default;

    // Getters
    const std::vector<PhysXStaticObject*>&  GetInvTriggers() const { return invTriggers; }
    const std::vector<StaticMeshObject*>&   GetVisTriggers() const { return visTriggers; }
    const std::vector<DynamicMeshObject*>&  GetAnimals()     const { return animals; }
    const std::vector<StaticMeshObject*>&   GetColliders()   const { return colliders; }
    const std::vector<DirectXMeshObject*>&  GetBackSets()    const { return backSets; }

    virtual void Init() = 0;
    virtual void ReplaceAnimals() = 0;
    virtual void ReplaceBonusMalus() = 0;

    // === DANS UNE AUTRE CLASSE ? === //
    void CreateCollidersCookedBlender(ChargeurOBJ& chargeur, std::string fileName, std::string filePath, STypeObject::Enum typeObject, bool isSceneQueryNeeded, bool isInBiomeA);                                                        // Ici on prends la forme cooké
    void CreateCollidersPhysXBlenderWithQuat(ChargeurOBJ& chargeur, PxVec3 size, PxQuat quat, PxReal restitution, float addToRadius, STypeObject::Enum typeObject, bool isInBiomeA, bool needRotationRandom);   // Ici on fait nous mêmes la forme avec une box
    void CreateCollidersPhysXBlenderWithTransform(ChargeurOBJ& chargeur, PxTransform transform, PxVec3 size, float restitution, STypeObject::Enum typeObject, bool isInBiomeA);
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
