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

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre1;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre2;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre3;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre4;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre5;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre6;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre7;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre8;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre9;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre10;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre11;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre12;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre13;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre14;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre15;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbre16;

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

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre1() { return chargeurBiomeColdArbre1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre2() { return chargeurBiomeColdArbre2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre3() { return chargeurBiomeColdArbre3.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre4() { return chargeurBiomeColdArbre4.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre5() { return chargeurBiomeColdArbre5.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre6() { return chargeurBiomeColdArbre6.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre7() { return chargeurBiomeColdArbre7.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre8() { return chargeurBiomeColdArbre8.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre9() { return chargeurBiomeColdArbre9.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre10() { return chargeurBiomeColdArbre10.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre11() { return chargeurBiomeColdArbre11.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre12() { return chargeurBiomeColdArbre12.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre13() { return chargeurBiomeColdArbre13.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre14() { return chargeurBiomeColdArbre14.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre15() { return chargeurBiomeColdArbre15.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdArbre16() { return chargeurBiomeColdArbre16.get(); }


    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdHouse() { return chargeurBiomeColdHouse.get(); }
};