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
    bool isInTunnel = false;
    bool isOnIce = false;

public:
    static VehicleManager& GetInstance() {
        static VehicleManager instance;
        return instance;
    }

    void Init();
    void HandleInput();

	Vehicle* GetVehicle() { return pVehicle; }

	bool const IsTakingBoost() { return isTakingBoost; }
    void SetIsTakingBoost(const bool _bool) { isTakingBoost = _bool; }

    bool const IsInTunnel() { return isInTunnel; }
    void SetIsInTunnel(const bool _bool) { isInTunnel = _bool; }

    bool const IsOnIce() { return isOnIce; }
    void SetIsOnIce(const bool _bool) { isOnIce = _bool; }

    void SideUpVehicle();

	XMMATRIX GetFrontLeftWheelRotation();
	XMMATRIX GetFrontRightWheelRotation();
	XMMATRIX GetBackLeftWheelRotation();
	XMMATRIX GetBackRightWheelRotation();

    void CleanUp();
};