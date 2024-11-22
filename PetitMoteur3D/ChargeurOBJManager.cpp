#include "stdafx.h"
#include "ChargeurOBJManager.h"

void ChargeurOBJManager::InitChargeurs() {

    // ========== BOOST ========== //
    chargeurBoost = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurBoost->Chargement(PM3D::ParametresChargement{ "bolt.obj", ".\\modeles\\" });

    // ========== SAPIN FROID ========== //
    chargeurSapinFroid = std::make_unique<PM3D::ChargeurOBJ>();
    chargeurSapinFroid->Chargement(PM3D::ParametresChargement{ "SapinFroid.obj", ".\\modeles\\" });

}