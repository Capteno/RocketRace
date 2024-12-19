#pragma once

#include "MoteurWindows.h"
#include "BiomeChaud.h"
#include "BiomeFroid.h"

#include <vector>

enum BiomeType {
	eBiomeWarm,
	eBiomeCold
};

class PlanetManager
{
private:
    PlanetManager() = default;
    ~PlanetManager() {
        for (auto& moutain : pMountains) {
            delete moutain;
            moutain = nullptr;
        }
        pMountains.clear();
    }

    PlanetManager(const PlanetManager&) = delete;
    PlanetManager& operator=(const PlanetManager&) = delete;

    std::vector<StaticMeshObject*> pMountains;
    StaticMeshObject* pSphere = nullptr;

    BiomeChaud* pBiomeWarm = new BiomeChaud();      // Biome A
    BiomeFroid* pBiomeCold = new BiomeFroid();      // Biome B
    Biome* pCurrentBiome = pBiomeWarm;              // On commence dans le Biome A
    Biome* pOtherBiome = pBiomeCold;    

    StaticMeshObject* pEquateur = nullptr;

    bool isChangingBiome;

public:
    static PlanetManager& GetInstance() {
        static PlanetManager instance;
        return instance;
    }

	// Getters
    std::vector<StaticMeshObject*>  GetMountains()&    { return pMountains; }
    StaticMeshObject*               GetSphere()         { return pSphere; }
    BiomeChaud*                     GetBiomeWarm()      { return pBiomeWarm; }
    BiomeFroid*                     GetBiomeCold()      { return pBiomeCold; }
    Biome*                          GetCurrentBiome()   { return pCurrentBiome; }
    StaticMeshObject*               GetEquateur()   { return pEquateur; }

    void SetIsChangingBiome(bool _bool) { isChangingBiome = _bool; }

    void InitAllObjects();
    void InitSphere();

    void InitMountains();

    void InitTriggerEquateur();

	void SimulateGravity();

    void Update();
    void UpdateCurrentBiome();
    void UpdatePhysXActors();
    void UpdateSoundsNewBiome();

    void Anime(float tempsEcoule);

	void Draw();
	void DrawShadowMap(STypeLight::Enum typeLight);

    std::vector<PxRigidActor*> GetPhysXActorsToRemove();
    void CheckIfRemovingDynamic(PxRigidActor* actor, std::vector<PxRigidActor*>& actorToRemove);
    void CheckIfRemovingStatic(PxRigidActor* actor, std::vector<PxRigidActor*>& actorToRemove);

    std::vector<PxRigidActor*> GetPhysXActorsTAdd(const Biome* biomeToLoadObjects);
    void AddPhysXObjectToManager(const Biome* biomeToLoadObjects);



    void Cleanup();
};