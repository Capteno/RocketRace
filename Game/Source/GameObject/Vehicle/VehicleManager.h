#pragma once

#include "GameObject/Vehicle/Vehicle.h"
#include "Utils/Singleton.h"

#include <memory>

namespace RocketRace
{
	class VehicleManager : public Singleton<VehicleManager>
	{
	private:
		std::unique_ptr<Vehicle> vehicle;

	public:
		void Init();

		void HandleInput();
		void SideUpVehicle();

		Vehicle* GetVehicle() noexcept { return vehicle.get(); }

		enum class Wheel
		{
			FrontRight = 1,
			FrontLeft = 2,
			BackRight = 3,
			BackLeft = 4
		};

		DirectX::XMMATRIX GetWheelRotation(Wheel wheel);
	};
} // namespace RocketRace
