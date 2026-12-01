#pragma once

#include "Ressource/ChargeurOBJ.h"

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
    static ChargeurOBJManager& GetInstance() noexcept {
        static ChargeurOBJManager instance;
        return instance;
    }

    void InitChargeurs();

    PM3D::ChargeurOBJ* GetChargeurOBJBoost() noexcept { return chargeurBoost.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJMalus() noexcept { return chargeurMalus.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmArbre1()  noexcept { return chargeurBiomeWarmArbre1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmArbre2()  noexcept { return chargeurBiomeWarmArbre2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHerbe()   noexcept { return chargeurBiomeWarmHerbe.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmBarriere()    noexcept { return chargeurBiomeWarmBarriere.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmBallot()      noexcept { return chargeurBiomeWarmBallot.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmCow()         noexcept { return chargeurBiomeWarmCow.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHouse()   noexcept { return chargeurBiomeWarmHouse.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeWarmHouse2()  noexcept { return chargeurBiomeWarmHouse2.get(); }
    PM3D::ChargeurOBJ* GetchargeurBiomeWarmStore()      noexcept { return chargeurBiomeWarmStore.get(); }

    PM3D::ChargeurOBJ* GetChargeurBiomeColdSapin() noexcept { return chargeurBiomeColdSapin.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbreSansFeuilles() noexcept { return chargeurBiomeColdArbreSansFeuilles.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbreSpruce() noexcept { return chargeurBiomeColdArbreSpruce.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre1() noexcept { return chargeurBiomeColdArbre1.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre2() noexcept { return chargeurBiomeColdArbre2.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre3() noexcept { return chargeurBiomeColdArbre3.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre4() noexcept { return chargeurBiomeColdArbre4.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre5() noexcept { return chargeurBiomeColdArbre5.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre6() noexcept { return chargeurBiomeColdArbre6.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre7() noexcept { return chargeurBiomeColdArbre7.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre8() noexcept { return chargeurBiomeColdArbre8.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre9() noexcept { return chargeurBiomeColdArbre9.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre10() noexcept { return chargeurBiomeColdArbre10.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre11() noexcept { return chargeurBiomeColdArbre11.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre12() noexcept { return chargeurBiomeColdArbre12.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre13() noexcept { return chargeurBiomeColdArbre13.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre14() noexcept { return chargeurBiomeColdArbre14.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre15() noexcept { return chargeurBiomeColdArbre15.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbre16() noexcept { return chargeurBiomeColdArbre16.get(); }
    PM3D::ChargeurOBJ* GetChargeurBiomeColdArbreNoel() noexcept { return chargeurBiomeColdArbreNoel.get(); }

    const std::vector<PM3D::ChargeurOBJ*>& GetChargeursForet() const noexcept { return chargeursForet; }
    const std::vector<PM3D::ChargeurOBJ*>& GetChargeursArbres() const noexcept { return chargeursArbres; }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdHouse() noexcept { return chargeurBiomeColdHouse.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdIgloo() noexcept { return chargeurBiomeColdIgloo.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdCastle() noexcept { return chargeurBiomeColdCastle.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdTour1() noexcept { return chargeurBiomeColdTour1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdTour2() noexcept { return chargeurBiomeColdTour2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdTour3() noexcept { return chargeurBiomeColdTour3.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur1() noexcept { return chargeurBiomeColdMur1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur2() noexcept { return chargeurBiomeColdMur2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur3() noexcept { return chargeurBiomeColdMur3.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur4() noexcept { return chargeurBiomeColdMur4.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdMur5() noexcept { return chargeurBiomeColdMur5.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdPenguin() noexcept { return chargeurBiomeColdPenguin.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdPenguinWithHat() noexcept { return chargeurBiomeColdPenguinWithHat.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdPolarBear() noexcept { return chargeurBiomeColdPolarBear.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdBarriere() noexcept { return chargeurBiomeColdBarriere.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdPetitCone() noexcept { return chargeurBiomeColdPetitCone.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdGrandCone() noexcept { return chargeurBiomeColdGrandCone.get(); }

    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdSnowman() noexcept { return chargeurBiomeColdSnowman.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeColdGift() noexcept { return chargeurBiomeColdGift.get(); }
};