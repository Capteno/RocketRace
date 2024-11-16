#pragma once

#include "MoteurWindows.h"

#include <vector>

class PlanetManager
{
private:
    PlanetManager() = default;
    ~PlanetManager() = default;

    PlanetManager(const PlanetManager&) = delete;
    PlanetManager& operator=(const PlanetManager&) = delete;

public:
    static PlanetManager& GetInstance() {
        static PlanetManager instance;
        return instance;
    }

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
};

