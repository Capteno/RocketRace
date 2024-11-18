#pragma once

#include "MoteurWindows.h"
#include "Biome.h"

#include <vector>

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

    // Setters
    void SetTunnelAB(StaticMeshObject* _pTunnel) { if (_pTunnel != nullptr) pTunnelAB = _pTunnel; }
    void SetTunnelBA(StaticMeshObject* _pTunnel) { if (_pTunnel != nullptr) pTunnelBA = _pTunnel; }
    void SetSphere(StaticMeshObject* _pSphere) { if (_pSphere != nullptr) pSphere = _pSphere; }
    void SetGravityCenter(DynamicMeshObject* _pGravityCenter) { if (_pGravityCenter != nullptr) pGravityCenter = _pGravityCenter; }
    void SetBiomeWarm(Biome* _pBiome) { pBiomeWarm = _pBiome; }
    void SetBiomeCold(Biome* _pBiome) { pBiomeCold = _pBiome; }

    void InitAllObjects();
    void InitCenterGravity();
    void InitSphere();
    void InitTunnelAB();
    void InitTunnelBA();
    void InitTunnels();
    void InitBiomeA();
    void InitBiomeB();
    void InitBiomes();

    void ReloadObjects(bool isAtoB);

    std::vector<PxRigidActor*> GetPhysXActorsToRemove();
    void CheckIfRemovingDynamic(PxRigidActor* actor, std::vector<PxRigidActor*>& actorToRemove);
    void CheckIfRemovingStatic(PxRigidActor* actor, std::vector<PxRigidActor*>& actorToRemove);

    std::vector<PxRigidActor*> GetPhysXActorsTAdd(const Biome* biomeToLoadObjects);
    void AddPhysXObjectToManager(const Biome* biomeToLoadObjects);
    void AddMeshObjectToManager(const Biome* biomeToLoadObjects);

    void Cleanup() {
        if (pTunnelAB) {
            delete pTunnelAB;
            pTunnelAB = nullptr;
        }
        if (pTunnelBA) {
            delete pTunnelBA;
            pTunnelBA = nullptr;
        }
        if (pSphere) {
            delete pSphere;
            pSphere = nullptr;
        }
        if (pGravityCenter) {
            delete pGravityCenter;
            pGravityCenter = nullptr;
        }
        if (pBiomeWarm) {
            pBiomeWarm->Cleanup();
            delete pBiomeWarm;
            pBiomeWarm = nullptr;
        }
        if (pBiomeCold) {
            pBiomeCold->Cleanup();
            delete pBiomeCold;
            pBiomeCold = nullptr;
        }
    }
};

