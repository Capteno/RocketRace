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

    //Planet* pPlanet = new Planet();

    StaticMeshObject* pTunnelAB = nullptr;
    StaticMeshObject* pTunnelBA = nullptr;
    StaticMeshObject* pSphere = nullptr;
    DynamicMeshObject* pGravityCenter = nullptr;
    Biome* pBiomeWarm = new Biome(); // Biome A
    Biome* pBiomeCold = new Biome(); // Biome B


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

    void InitAllObjects();
    void InitCenterGravity();
    void InitSphere();

    void InitTunnelAB();
    void InitTunnelBA();

	void SimulateGravity();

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

