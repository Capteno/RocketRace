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

public:
    static VehicleManager& GetInstance() {
        static VehicleManager instance;
        return instance;
    }

    void Init();
    void CleanUp();

    void HandleInput();
    void SideUpVehicle();

	Vehicle* GetVehicle() { return pVehicle; } 

	enum Wheel
	{
		FrontRight = 1,
		FrontLeft = 2,
		BackRight = 3,
		BackLeft = 4
	};

	XMMATRIX GetWheelRotation(Wheel wheel);
};