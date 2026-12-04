#pragma once

#include "Ressource/ChargeurOBJ.h"

#include <memory>
#include <vector>

namespace PM3D
{
    class ChargeurOBJManager
    {
    private:
        ChargeurOBJManager() = default;
        ~ChargeurOBJManager() = default;

        ChargeurOBJManager(const ChargeurOBJManager&) = delete;
        ChargeurOBJManager& operator=(const ChargeurOBJManager&) = delete;

        std::unique_ptr<ChargeurOBJ> chargeurBoost;
        std::unique_ptr<ChargeurOBJ> chargeurMalus;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmArbre1;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmArbre2;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmHerbe;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmBarriere;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmBallot;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmCow;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmHouse;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmHouse2;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeWarmStore;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdSapin;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbreSansFeuilles;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbreSpruce;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre1;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre2;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre3;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre4;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre5;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre6;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre7;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre8;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre9;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre10;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre11;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre12;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre13;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre14;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre15;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbre16;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdArbreNoel;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdHouse; 
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdIgloo;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdCastle;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdTour1;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdTour2;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdTour3;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdMur1;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdMur2;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdMur3;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdMur4;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdMur5;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdPenguin;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdPenguinWithHat;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdPolarBear;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdBarriere;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdPetitCone;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdGrandCone;

        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdSnowman;
        std::unique_ptr<ChargeurOBJ> chargeurBiomeColdGift;

        std::vector<ChargeurOBJ*> chargeursForet;
        std::vector<ChargeurOBJ*> chargeursArbres;

    public:
        static ChargeurOBJManager& GetInstance() noexcept {
            static ChargeurOBJManager instance;
            return instance;
        }

        void InitChargeurs();

        ChargeurOBJ* GetChargeurOBJBoost() noexcept { return chargeurBoost.get(); }
        ChargeurOBJ* GetChargeurOBJMalus() noexcept { return chargeurMalus.get(); }

        ChargeurOBJ* GetChargeurOBJBiomeWarmArbre1()  noexcept { return chargeurBiomeWarmArbre1.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeWarmArbre2()  noexcept { return chargeurBiomeWarmArbre2.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeWarmHerbe()   noexcept { return chargeurBiomeWarmHerbe.get(); }

        ChargeurOBJ* GetChargeurOBJBiomeWarmBarriere()    noexcept { return chargeurBiomeWarmBarriere.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeWarmBallot()      noexcept { return chargeurBiomeWarmBallot.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeWarmCow()         noexcept { return chargeurBiomeWarmCow.get(); }

        ChargeurOBJ* GetChargeurOBJBiomeWarmHouse()   noexcept { return chargeurBiomeWarmHouse.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeWarmHouse2()  noexcept { return chargeurBiomeWarmHouse2.get(); }
        ChargeurOBJ* GetchargeurBiomeWarmStore()      noexcept { return chargeurBiomeWarmStore.get(); }

        ChargeurOBJ* GetChargeurBiomeColdSapin() noexcept { return chargeurBiomeColdSapin.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbreSansFeuilles() noexcept { return chargeurBiomeColdArbreSansFeuilles.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbreSpruce() noexcept { return chargeurBiomeColdArbreSpruce.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre1() noexcept { return chargeurBiomeColdArbre1.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre2() noexcept { return chargeurBiomeColdArbre2.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre3() noexcept { return chargeurBiomeColdArbre3.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre4() noexcept { return chargeurBiomeColdArbre4.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre5() noexcept { return chargeurBiomeColdArbre5.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre6() noexcept { return chargeurBiomeColdArbre6.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre7() noexcept { return chargeurBiomeColdArbre7.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre8() noexcept { return chargeurBiomeColdArbre8.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre9() noexcept { return chargeurBiomeColdArbre9.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre10() noexcept { return chargeurBiomeColdArbre10.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre11() noexcept { return chargeurBiomeColdArbre11.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre12() noexcept { return chargeurBiomeColdArbre12.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre13() noexcept { return chargeurBiomeColdArbre13.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre14() noexcept { return chargeurBiomeColdArbre14.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre15() noexcept { return chargeurBiomeColdArbre15.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbre16() noexcept { return chargeurBiomeColdArbre16.get(); }
        ChargeurOBJ* GetChargeurBiomeColdArbreNoel() noexcept { return chargeurBiomeColdArbreNoel.get(); }

        const std::vector<ChargeurOBJ*>& GetChargeursForet() const noexcept { return chargeursForet; }
        const std::vector<ChargeurOBJ*>& GetChargeursArbres() const noexcept { return chargeursArbres; }

        ChargeurOBJ* GetChargeurOBJBiomeColdHouse() noexcept { return chargeurBiomeColdHouse.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdIgloo() noexcept { return chargeurBiomeColdIgloo.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdCastle() noexcept { return chargeurBiomeColdCastle.get(); }

        ChargeurOBJ* GetChargeurOBJBiomeColdTour1() noexcept { return chargeurBiomeColdTour1.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdTour2() noexcept { return chargeurBiomeColdTour2.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdTour3() noexcept { return chargeurBiomeColdTour3.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdMur1() noexcept { return chargeurBiomeColdMur1.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdMur2() noexcept { return chargeurBiomeColdMur2.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdMur3() noexcept { return chargeurBiomeColdMur3.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdMur4() noexcept { return chargeurBiomeColdMur4.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdMur5() noexcept { return chargeurBiomeColdMur5.get(); }

        ChargeurOBJ* GetChargeurOBJBiomeColdPenguin() noexcept { return chargeurBiomeColdPenguin.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdPenguinWithHat() noexcept { return chargeurBiomeColdPenguinWithHat.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdPolarBear() noexcept { return chargeurBiomeColdPolarBear.get(); }

        ChargeurOBJ* GetChargeurOBJBiomeColdBarriere() noexcept { return chargeurBiomeColdBarriere.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdPetitCone() noexcept { return chargeurBiomeColdPetitCone.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdGrandCone() noexcept { return chargeurBiomeColdGrandCone.get(); }

        ChargeurOBJ* GetChargeurOBJBiomeColdSnowman() noexcept { return chargeurBiomeColdSnowman.get(); }
        ChargeurOBJ* GetChargeurOBJBiomeColdGift() noexcept { return chargeurBiomeColdGift.get(); }
    };
} // namespace PM3D
