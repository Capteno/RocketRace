#include "stdafx.h"
#include "ChargeurOBJManager.h"

void ChargeurOBJManager::InitChargeurs() {

    // ========== BOOST ========== //
    chargeurBoost = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBoost->Chargement(PM3D::ParametresChargement{ "bolt.obj", ".\\modeles\\" });

    // ========== ARBRE 1 BIOME CHAUD ========== //
    chargeurBiomeWarmArbre1 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmArbre1->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Arbre1.obj", ".\\modeles\\BiomeChaud\\Arbres\\" });

    // ========== ARBRE 2 BIOME CHAUD ========== //
    chargeurBiomeWarmArbre2 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmArbre2->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Arbre2.obj", ".\\modeles\\BiomeChaud\\Arbres\\" });

    // ========== ARBRE 2 BIOME CHAUD ========== //
    chargeurBiomeWarmHerbe = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmHerbe->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Herbe.obj", ".\\modeles\\BiomeChaud\\Arbres\\" });

    // ========== BARRIERE BIOME CHAUD ========== //
    chargeurBiomeWarmBarriere = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmBarriere->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Barriere.obj", ".\\modeles\\BiomeChaud\\" });

    // ========== BALLOTS BIOME CHAUD ========== //
    chargeurBiomeWarmBallot = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmBallot->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Ballot.obj", ".\\modeles\\BiomeChaud\\" });

    // ========== VACHE BIOME CHAUD ========== //
    chargeurBiomeWarmCow = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmCow->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Vache.obj", ".\\modeles\\BiomeChaud\\" });

    // ========== MAISON 1 BIOME CHAUD ========== //
    chargeurBiomeWarmHouse = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmHouse->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Maison.obj", ".\\modeles\\BiomeChaud\\Maison\\" });

    // ========== MAISON 2 BIOME CHAUD ========== //
    chargeurBiomeWarmHouse2 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmHouse2->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Maison2.obj", ".\\modeles\\BiomeChaud\\Maison\\" });

    // ========== STORE BIOME CHAUD ========== //
    chargeurBiomeWarmStore = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeWarmStore->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Store.obj", ".\\modeles\\BiomeChaud\\Maison\\" });

    // ========== SAPIN BIOME FROID ========== //
    chargeurBiomeColdSapin = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdSapin->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Sapin.obj", ".\\modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE SANS FEUILLES BIOME FROID ========== //
    chargeurBiomeColdArbreSansFeuilles = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbreSansFeuilles->Chargement(PM3D::ParametresChargement{ "BiomeFroid_ArbreSansFeuilles.obj", ".\\modeles\\BiomeFroid\\Arbres\\" });

    // ========== ARBRE SPRUCE BIOME FROID ========== //
    chargeurBiomeColdArbreSpruce = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdArbreSpruce->Chargement(PM3D::ParametresChargement{ "BiomeFroid_Spruce.obj", ".\\modeles\\BiomeFroid\\Arbres\\" });

    // ========== HOUSE BIOME FROID ========== //
    chargeurBiomeColdHouse = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeColdHouse->Chargement(PM3D::ParametresChargement{ "BiomeFroid_House.obj", ".\\modeles\\BiomeFroid\\Maison\\" });
}