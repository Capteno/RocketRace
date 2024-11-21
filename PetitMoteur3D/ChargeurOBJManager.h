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

public:
    static ChargeurOBJManager& GetInstance() {
        static ChargeurOBJManager instance;
        return instance;
    }

    void InitChargeurs();

    PM3D::ChargeurOBJ* GetChargeurOBJBoost() { return chargeurBoost.get(); }
};