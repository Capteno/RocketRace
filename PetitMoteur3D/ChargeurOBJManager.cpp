#include "stdafx.h"
#include "ChargeurOBJManager.h"

void ChargeurOBJManager::InitChargeurs() {

    // ========== BOOST ========== //
    chargeurBoost = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBoost->Chargement(PM3D::ParametresChargement{ "bolt.obj", ".\\modeles\\" });

    // ========== ARBRE 1 BIOME CHAUD ========== //
    chargeurBiomeChaudArbre1 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeChaudArbre1->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Arbre1.obj", ".\\modeles\\BiomeChaud\\Arbres\\" });

    // ========== ARBRE 1 BIOME CHAUD ========== //
    chargeurBiomeChaudArbre2 = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeChaudArbre2->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Arbre2.obj", ".\\modeles\\BiomeChaud\\Arbres\\" });

    // ========== BARRIERE BIOME CHAUD ========== //
    chargeurBiomeChaudBarriere = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBiomeChaudBarriere->Chargement(PM3D::ParametresChargement{ "BiomeChaud_Barriere.obj", ".\\modeles\\BiomeChaud\\" });

    // ========== SAPIN FROID ========== //
    chargeurSapinFroid = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurSapinFroid->Chargement(PM3D::ParametresChargement{ "SapinFroid.obj", ".\\modeles\\" });

}