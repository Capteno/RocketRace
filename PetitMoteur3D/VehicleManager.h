#pragma once

#include "GameObject/Vehicle.h"

class VehicleManager
{
private:
    VehicleManager() = default;
    ~VehicleManager() = default;

    VehicleManager(const VehicleManager&) = delete;
    VehicleManager& operator=(const VehicleManager&) = delete;

	Vehicle* pVehicle;

    bool isTakingBoost = false;

public:
    static VehicleManager& GetInstance() {
        static VehicleManager instance;
        return instance;
    }

    void Init();
    void HandleInput();

	Vehicle* GetVehicle() { return pVehicle; }
	bool IsTakingBoost() { return isTakingBoost; }

    void SetIsTakingBoost(bool _bool) { isTakingBoost = _bool; }

	XMMATRIX VehicleManager::GetFrontLeftWheelRotation();
	XMMATRIX VehicleManager::GetFrontRightWheelRotation();
	XMMATRIX VehicleManager::GetBackLeftWheelRotation();
	XMMATRIX VehicleManager::GetBackRightWheelRotation();

    void CleanUp();
};