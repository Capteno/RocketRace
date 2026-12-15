#pragma once

#include "GameObject/Vehicle/Vehicle.h"
#include "Utils/Singleton.h"

#include <memory>

namespace RocketRace
{
	class VehicleManager : public Singleton<VehicleManager>
	{
	public:
		// Indice de la forme PhysX de chaque roue dans l'acteur du véhicule
		enum class Wheel
		{
			FrontRight = 1,
			FrontLeft = 2,
			BackRight = 3,
			BackLeft = 4
		};

	private:
		std::unique_ptr<Vehicle> vehicle;

		void SideUpVehicle();

	public:
		// ===== Cycle de vie =====
		void Init();
		void HandleInput();

		// ===== Accesseurs =====
		Vehicle* GetVehicle() noexcept { return vehicle.get(); }
		DirectX::XMMATRIX GetWheelRotation(Wheel wheel);
	};
} // namespace RocketRace
