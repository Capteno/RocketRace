#pragma once

#include "ChargeurOBJ.h"

#include <memory>

class ChargeurOBJManager
{
private:
    ChargeurOBJManager() = default;
    ~ChargeurOBJManager() = default;

    ChargeurOBJManager(const ChargeurOBJManager&) = delete;
    ChargeurOBJManager& operator=(const ChargeurOBJManager&) = delete;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBoost;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmArbre1;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmArbre2;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmHerbe;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmBarriere;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmBallot;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmCow;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmHouse;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmHouse2;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeWarmStore;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdSapin;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbreSansFeuilles;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbreSpruce;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdHouse;

public:
    static ChargeurOBJManager& GetInstance() {
        static ChargeurOBJManager instance;
        return instance;
    }

    void InitChargeurs();

    PM3D::ChargeurOBJ* GetChargeurOBJBoost() { return chargeurBoost.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmArbre1() { return chargeurBiomeWarmArbre1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmArbre2() { return chargeurBiomeWarmArbre2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHerbe() { return chargeurBiomeWarmHerbe.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmBarriere() { return chargeurBiomeWarmBarriere.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmBallot() { return chargeurBiomeWarmBallot.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmCow() { return chargeurBiomeWarmCow.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHouse() { return chargeurBiomeWarmHouse.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHouse2() { return chargeurBiomeWarmHouse2.get(); }
    PM3D::ChargeurOBJ* GetchargeurBiomeWarmStore() { return chargeurBiomeWarmStore.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdSapin() { return chargeurBiomeColdSapin.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbreSansFeuilles() { return chargeurBiomeColdArbreSansFeuilles.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbreSpruce() { return chargeurBiomeColdArbreSpruce.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdHouse() { return chargeurBiomeColdHouse.get(); }
};