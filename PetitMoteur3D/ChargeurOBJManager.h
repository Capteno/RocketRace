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
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurMalus;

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
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdArbreNoel;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdHouse; 
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdIgloo;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdCastle;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdTour1;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdTour2;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdTour3;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdMur1;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdMur2;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdMur3;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdMur4;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdMur5;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdPenguin;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdPenguinWithHat;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdPolarBear;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdBarriere;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdPetitCone;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdGrandCone;

    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdSnowman;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeColdGift;

    std::vector<PM3D::ChargeurOBJ*> chargeursForet;
    std::vector<PM3D::ChargeurOBJ*> chargeursArbres;

public:
    static ChargeurOBJManager& GetInstance() {
        static ChargeurOBJManager instance;
        return instance;
    }

    void InitChargeurs();

    PM3D::ChargeurOBJ* GetChargeurOBJBoost() { return chargeurBoost.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJMalus() { return chargeurMalus.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmArbre1() { return chargeurBiomeWarmArbre1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmArbre2() { return chargeurBiomeWarmArbre2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHerbe() { return chargeurBiomeWarmHerbe.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmBarriere() { return chargeurBiomeWarmBarriere.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmBallot() { return chargeurBiomeWarmBallot.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmCow() { return chargeurBiomeWarmCow.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHouse() { return chargeurBiomeWarmHouse.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHouse2() { return chargeurBiomeWarmHouse2.get(); }
    PM3D::ChargeurOBJ* GetchargeurBiomeWarmStore() { return chargeurBiomeWarmStore.get(); }

    PM3D::ChargeurOBJ* GetChargeurBiomeColdSapin() { return chargeurBiomeColdSapin.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbreSansFeuilles() { return chargeurBiomeColdArbreSansFeuilles.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbreSpruce() { return chargeurBiomeColdArbreSpruce.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre1() { return chargeurBiomeColdArbre1.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre2() { return chargeurBiomeColdArbre2.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre3() { return chargeurBiomeColdArbre3.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre4() { return chargeurBiomeColdArbre4.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre5() { return chargeurBiomeColdArbre5.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre6() { return chargeurBiomeColdArbre6.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre7() { return chargeurBiomeColdArbre7.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre8() { return chargeurBiomeColdArbre8.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre9() { return chargeurBiomeColdArbre9.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre10() { return chargeurBiomeColdArbre10.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre11() { return chargeurBiomeColdArbre11.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre12() { return chargeurBiomeColdArbre12.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre13() { return chargeurBiomeColdArbre13.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre14() { return chargeurBiomeColdArbre14.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre15() { return chargeurBiomeColdArbre15.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre16() { return chargeurBiomeColdArbre16.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbreNoel() { return chargeurBiomeColdArbreNoel.get(); }

    std::vector<PM3D::ChargeurOBJ*> GetChargeursForet() { return chargeursForet; }
    std::vector<PM3D::ChargeurOBJ*> GetChargeursArbres() { return chargeursArbres; }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdHouse() { return chargeurBiomeColdHouse.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdIgloo() { return chargeurBiomeColdIgloo.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdCastle() { return chargeurBiomeColdCastle.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdTour1() { return chargeurBiomeColdTour1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdTour2() { return chargeurBiomeColdTour2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdTour3() { return chargeurBiomeColdTour3.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur1() { return chargeurBiomeColdMur1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur2() { return chargeurBiomeColdMur2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur3() { return chargeurBiomeColdMur3.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur4() { return chargeurBiomeColdMur4.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur5() { return chargeurBiomeColdMur5.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdPenguin() { return chargeurBiomeColdPenguin.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdPenguinWithHat() { return chargeurBiomeColdPenguinWithHat.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdPolarBear() { return chargeurBiomeColdPolarBear.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdBarriere() { return chargeurBiomeColdBarriere.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdPetitCone() { return chargeurBiomeColdPetitCone.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdGrandCone() { return chargeurBiomeColdGrandCone.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdSnowman() { return chargeurBiomeColdSnowman.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdGift() { return chargeurBiomeColdGift.get(); }
};