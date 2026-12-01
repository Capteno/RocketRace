#include "stdafx.h"
#include "Ressource/ChargeurOBJManager.h"

void ChargeurOBJManager::InitChargeurs() {

    // ========== BOOST ========== //
    chargeurBoost = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBoost->Chargement(PM3D::ParametresChargement{ "bolt.obj", ".\\Modeles\\Global\\Utils\\" });

    // ========== MALUS ========== //
    chargeurMalus = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurMalus->Chargement(PM3D::ParametresChargement{ "malus.obj", ".\\Modeles\\Global\\Utils\\" });

    // =======================================================================================================//
    // ========================================= BIOME CHAUD =================================================//
    // =======================================================================================================//

    // ========== ARBRE 1 BIOME CHAUD ========== //
    chargeurBiomeWarmArbre1 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmArbre1->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Arbre1.obj", ".\\Modeles\\BiomeChaud\\Arbres\\" });

    // ========== ARBRE 2 BIOME CHAUD ========== //
    chargeurBiomeWarmArbre2 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmArbre2->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Arbre2.obj", ".\\Modeles\\BiomeChaud\\Arbres\\" });

    // ========== ARBRE 2 BIOME CHAUD ========== //
    chargeurBiomeWarmHerbe = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmHerbe->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Herbe.obj", ".\\Modeles\\BiomeChaud\\Arbres\\" });

    // ========== BARRIERE BIOME CHAUD ========== //
    chargeurBiomeWarmBarriere = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmBarriere->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Barriere.obj", ".\\Modeles\\BiomeChaud\\Props\\" });

    // ========== BALLOTS BIOME CHAUD ========== //
    chargeurBiomeWarmBallot = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmBallot->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Ballot.obj", ".\\Modeles\\BiomeChaud\\Props\\" });

    // ========== VACHE BIOME CHAUD ========== //
    chargeurBiomeWarmCow = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmCow->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Vache.obj", ".\\Modeles\\BiomeChaud\\Animaux\\" });

    // ========== MAISON 1 BIOME CHAUD ========== //
    chargeurBiomeWarmHouse = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmHouse->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Maison.obj", ".\\Modeles\\BiomeChaud\\Buildings\\" });

    // ========== MAISON 2 BIOME CHAUD ========== //
    chargeurBiomeWarmHouse2 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmHouse2->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Maison2.obj", ".\\Modeles\\BiomeChaud\\Buildings\\" });

    // ========== STORE BIOME CHAUD ========== //
    chargeurBiomeWarmStore = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmStore->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Store.obj", ".\\Modeles\\BiomeChaud\\Buildings\\" });

    // =======================================================================================================//
    // ========================================= BIOME FROID =================================================//
    // =======================================================================================================//

    // ========== SAPIN BIOME FROID ========== //
    //chargeurBiomeColdSapin = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdSapin = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdSapin->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Sapin.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE SANS FEUILLES BIOME FROID ========== //
    chargeurBiomeColdArbreSansFeuilles = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbreSansFeuilles->Chargement(PM3D::ParametresChargement{ "BiomeFroid_ArbreSansFeuilles.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE SPRUCE BIOME FROID ========== //
    chargeurBiomeColdArbreSpruce = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbreSpruce->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Spruce.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 1 BIOME FROID ========== //
    chargeurBiomeColdArbre1 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre1->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre1.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 2 BIOME FROID ========== //
    chargeurBiomeColdArbre2 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre2->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre2.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 3 BIOME FROID ========== //
    chargeurBiomeColdArbre3 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre3->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre3.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 4 BIOME FROID ========== //
    chargeurBiomeColdArbre4 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre4->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre4.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 5 BIOME FROID ========== //
    chargeurBiomeColdArbre5 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre5->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre5.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 6 BIOME FROID ========== //
    chargeurBiomeColdArbre6 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre6->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre6.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 7 BIOME FROID ========== //
    chargeurBiomeColdArbre7 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre7->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre7.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 8 BIOME FROID ========== //
    chargeurBiomeColdArbre8 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre8->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre8.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 9 BIOME FROID ========== //
    chargeurBiomeColdArbre9 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre9->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre9.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 10 BIOME FROID ========== //
    chargeurBiomeColdArbre10 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre10->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre10.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 11 BIOME FROID ========== //
    chargeurBiomeColdArbre11 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre11->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre11.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 12 BIOME FROID ========== //
    chargeurBiomeColdArbre12 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre12->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre12.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 13 BIOME FROID ========== //
    chargeurBiomeColdArbre13 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre13->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre13.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 14 BIOME FROID ========== //
    chargeurBiomeColdArbre14 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre14->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre14.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 15 BIOME FROID ========== //
    chargeurBiomeColdArbre15 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre15->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre15.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE 16 BIOME FROID ========== //
    chargeurBiomeColdArbre16 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbre16->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Arbre16.obj", ".\\Modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE NOEL BIOME FROID ========== //
    chargeurBiomeColdArbreNoel = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbreNoel->Chargement(PM3D::ParametresChargement{ "BiomeFroid_ArbreNoel.obj", ".\\Modeles\\BiomeFroid\\Props\\" });

    // ========== HOUSE BIOME FROID ========== //
    chargeurBiomeColdHouse = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdHouse->Chargement(PM3D::ParametresChargement{ "BiomeFroid_House.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });

    // ========== IGLOO BIOME FROID ========== //
    chargeurBiomeColdIgloo = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdIgloo->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Igloo.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });

    // ========== CASTLE BIOME FROID ========== //
    chargeurBiomeColdCastle = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdCastle->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Chateau.obj", ".\\Modeles\\BiomeFroid\\Maison\\" });

    // ========== TOUR 1 BIOME FROID ========== //
    chargeurBiomeColdTour1 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdTour1->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Tour1.obj", ".\\Modeles\\BiomeFroid\\Murs\\" });

    // ========== TOUR 2 BIOME FROID ========== //
    chargeurBiomeColdTour2 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdTour2->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Tour2.obj", ".\\Modeles\\BiomeFroid\\Murs\\" });

    // ========== TOUR 3 BIOME FROID ========== //
    chargeurBiomeColdTour3 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdTour3->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Tour3.obj", ".\\Modeles\\BiomeFroid\\Murs\\" });

    // ========== MUR 1 BIOME FROID ========== //
    chargeurBiomeColdMur1 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdMur1->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Mur1.obj", ".\\Modeles\\BiomeFroid\\Murs\\" });

    // ========== MUR 2 BIOME FROID ========== //
    chargeurBiomeColdMur2 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdMur2->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Mur2.obj", ".\\Modeles\\BiomeFroid\\Murs\\" });

    // ========== MUR 3 BIOME FROID ========== //
    chargeurBiomeColdMur3 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdMur3->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Mur3.obj", ".\\Modeles\\BiomeFroid\\Murs\\" });

    // ========== MUR 4 BIOME FROID ========== //
    chargeurBiomeColdMur4 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdMur4->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Mur4.obj", ".\\Modeles\\BiomeFroid\\Murs\\" });

    // ========== MUR 5 BIOME FROID ========== //
    chargeurBiomeColdMur5 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdMur5->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Mur5.obj", ".\\Modeles\\BiomeFroid\\Murs\\" });

    // ========== PENGUIN BIOME FROID ========= //
    chargeurBiomeColdPenguin = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdPenguin->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Penguin.obj", ".\\Modeles\\BiomeFroid\\Animaux\\" });

    // ========== PENGUIN WITH HAT BIOME FROID ========= //
    chargeurBiomeColdPenguinWithHat = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdPenguinWithHat->Chargement(PM3D::ParametresChargement{ "BiomeFroid_PenguinWithHat.obj", ".\\Modeles\\BiomeFroid\\Animaux\\" });

    // ========== POLAR BEAR BIOME FROID ========= //
    chargeurBiomeColdPolarBear = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdPolarBear->Chargement(PM3D::ParametresChargement{ "BiomeFroid_PolarBear.obj", ".\\Modeles\\BiomeFroid\\Animaux\\" });

    // ========== BARRIERE BIOME FROID ========= //
    chargeurBiomeColdBarriere = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdBarriere->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Barriere.obj", ".\\Modeles\\BiomeFroid\\Travaux\\" });

    // ========== PETIT CONE BIOME FROID ========= //
    chargeurBiomeColdPetitCone = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdPetitCone->Chargement(PM3D::ParametresChargement{ "BiomeFroid_PetitCone.obj", ".\\Modeles\\BiomeFroid\\Travaux\\" });

    // ========== GRAND CONE BIOME FROID ========= //
    chargeurBiomeColdGrandCone = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdGrandCone->Chargement(PM3D::ParametresChargement{ "BiomeFroid_GrandCone.obj", ".\\Modeles\\BiomeFroid\\Travaux\\" });

    // ========== SNOWMAN BIOME FROID ========= //
    chargeurBiomeColdSnowman = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdSnowman->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Snowman.obj", ".\\Modeles\\BiomeFroid\\Props\\" });

    // ========== GIFT BIOME FROID ========= //
    chargeurBiomeColdGift = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdGift->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Gift.obj", ".\\Modeles\\BiomeFroid\\Props\\" });

    chargeursForet.push_back(GetChargeurBiomeColdSapin());
    chargeursForet.push_back(GetChargeurBiomeColdArbreSansFeuilles());
    chargeursForet.push_back(GetChargeurBiomeColdArbreSpruce());
    chargeursForet.push_back(GetChargeurBiomeColdArbre1());
    chargeursForet.push_back(GetChargeurBiomeColdArbre2());
    chargeursForet.push_back(GetChargeurBiomeColdArbre3());
    chargeursForet.push_back(GetChargeurBiomeColdArbre4());
    chargeursForet.push_back(GetChargeurBiomeColdArbre5());
    chargeursForet.push_back(GetChargeurBiomeColdArbre6());
    chargeursForet.push_back(GetChargeurBiomeColdArbre7());
    chargeursForet.push_back(GetChargeurBiomeColdArbre8());
    chargeursForet.push_back(GetChargeurBiomeColdArbre9());
    chargeursForet.push_back(GetChargeurBiomeColdArbre10());
    chargeursForet.push_back(GetChargeurBiomeColdArbre11());
    chargeursForet.push_back(GetChargeurBiomeColdArbre12());
    chargeursForet.push_back(GetChargeurBiomeColdArbre13());
    chargeursForet.push_back(GetChargeurBiomeColdArbre14());
    chargeursForet.push_back(GetChargeurBiomeColdArbre15());
    chargeursForet.push_back(GetChargeurBiomeColdArbre16());

    chargeursArbres.push_back(GetChargeurBiomeColdArbre1());
    chargeursArbres.push_back(GetChargeurBiomeColdArbre5());
    chargeursArbres.push_back(GetChargeurBiomeColdArbre6());
    chargeursArbres.push_back(GetChargeurBiomeColdArbre7());
}