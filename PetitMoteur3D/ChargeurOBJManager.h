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
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeChaudArbre1;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeChaudArbre2;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurBiomeChaudBarriere;
    std::unique_ptr<PM3D::ChargeurOBJ> chargeurSapinFroid;

public:
    static ChargeurOBJManager& GetInstance() {
        static ChargeurOBJManager instance;
        return instance;
    }

    void InitChargeurs();

    PM3D::ChargeurOBJ* GetChargeurOBJBoost() { return chargeurBoost.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeChaudArbre1() { return chargeurBiomeChaudArbre1.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeChaudArbre2() { return chargeurBiomeChaudArbre2.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJBiomeChaudBarriere() { return chargeurBiomeChaudBarriere.get(); }
    PM3D::ChargeurOBJ* GetChargeurOBJSapinFroid() { return chargeurSapinFroid.get(); }
};