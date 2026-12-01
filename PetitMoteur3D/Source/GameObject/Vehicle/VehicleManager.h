#pragma once

#include "GameObject/Vehicle/Vehicle.h"

class VehicleManager
{
private:
    VehicleManager() = default;
    ~VehicleManager() = default;

    VehicleManager(const VehicleManager&) = delete;
    VehicleManager& operator=(const VehicleManager&) = delete;

	Vehicle* pVehicle;

public:
    static VehicleManager& GetInstance() noexcept {
        static VehicleManager instance;
        return instance;
    }

    void Init();
    void CleanUp() noexcept;

    void HandleInput();
    void SideUpVehicle();

	Vehicle* GetVehicle() noexcept { return pVehicle; } 

	enum Wheel
	{
		FrontRight = 1,
		FrontLeft = 2,
		BackRight = 3,
		BackLeft = 4
	};

	XMMATRIX GetWheelRotation(Wheel wheel);
};