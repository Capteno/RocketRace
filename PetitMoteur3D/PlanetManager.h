#pragma once

#include "MoteurWindows.h"
#include "Biome.h"

#include <vector>

enum BiomeType {
	eBiomeWarm,
	eBiomeCold
};

class PlanetManager
{
private:
    PlanetManager() = default;
    ~PlanetManager() = default;

    PlanetManager(const PlanetManager&) = delete;
    PlanetManager& operator=(const PlanetManager&) = delete;

    StaticMeshObject* pTunnelAB = nullptr;
    StaticMeshObject* pTunnelBA = nullptr;
    StaticMeshObject* pSphere = nullptr;
    DynamicMeshObject* pGravityCenter = nullptr;
    Biome* pBiomeWarm = new Biome();    // Biome A
    Biome* pBiomeCold = new Biome();    // Biome B
    Biome* pCurrentBiome = pBiomeWarm;  // On commence dans le Biome A
    Biome* pOtherBiome = pBiomeCold;    

    bool isChangingBiome;

public:
    static PlanetManager& GetInstance() {
        static PlanetManager instance;
        return instance;
    }

	// Getters
    StaticMeshObject* GetTunnelAB() { return pTunnelAB; }
    StaticMeshObject* GetTunnelBA() { return pTunnelBA; }
    StaticMeshObject* GetSphere() { return pSphere; }
    DynamicMeshObject* GetGravityCenter() { return pGravityCenter; }
    Biome* GetBiomeWarm() { return pBiomeWarm; }
    Biome* GetBiomeCold() { return pBiomeCold; }

    void SetIsChangingBiome(bool _bool) { isChangingBiome = _bool; }

    void InitAllObjects();
    void InitCenterGravity();
    void InitSphere();

    void InitTunnelAB();
    void InitTunnelBA();

	void SimulateGravity();

    void UpdateCurrentBiome();
    void UpdateActorsPhysX();
	void Update();

    void Anime(float tempsEcoule);

	void Draw();

    std::vector<PxRigidActor*> GetPhysXActorsToRemove();
    void CheckIfRemovingDynamic(PxRigidActor* actor, std::vector<PxRigidActor*>& actorToRemove);
    void CheckIfRemovingStatic(PxRigidActor* actor, std::vector<PxRigidActor*>& actorToRemove);

    std::vector<PxRigidActor*> GetPhysXActorsTAdd(const Biome* biomeToLoadObjects);
    void AddPhysXObjectToManager(const Biome* biomeToLoadObjects);



    void Cleanup();
};