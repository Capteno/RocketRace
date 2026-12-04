#pragma once

#include "GameObject/Vehicle/Vehicle.h"

#include <memory>

namespace PM3D
{
    class VehicleManager
    {
    private:
        VehicleManager() = default;
        ~VehicleManager() = default;

        VehicleManager(const VehicleManager&) = delete;
        VehicleManager& operator=(const VehicleManager&) = delete;

    	std::unique_ptr<Vehicle> pVehicle;

    public:
        static VehicleManager& GetInstance() noexcept {
            static VehicleManager instance;
            return instance;
        }

        void Init();
        void CleanUp() noexcept;

        void HandleInput();
        void SideUpVehicle();

    	Vehicle* GetVehicle() noexcept { return pVehicle.get(); }

    	enum Wheel
    	{
    		FrontRight = 1,
    		FrontLeft = 2,
    		BackRight = 3,
    		BackLeft = 4
    	};

    	DirectX::XMMATRIX GetWheelRotation(Wheel wheel);
    };
} // namespace PM3D
