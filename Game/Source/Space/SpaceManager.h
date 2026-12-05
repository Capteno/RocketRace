#pragma once

#include "GameObject/DirectXMeshObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightId.h"
#include "Utils/Singleton.h"

#include <memory>

namespace RocketRace
{
	class SpaceManager : public Singleton<SpaceManager>
	{
	private:
		std::unique_ptr<DirectXMeshObject> pObjectSkybox;
		std::unique_ptr<StaticMeshObject> pStorm;

		unsigned int level = 0;
		bool isStormHemisphereTop = true;

	public:
		float GetPercent(); // Distance en pourcentage entre le véhicule et la tempete

		StaticMeshObject* GetStorm() noexcept { return pStorm.get(); }
		bool GetIsStormHemisphereTop() const noexcept { return isStormHemisphereTop; }

		int  GetCurrentLevel() const noexcept { return level; }
		void RestartLevel() noexcept { level = 1; VehicleManager::GetInstance().GetVehicle()->RestartLevel(); }
		void RestartGame();

		void Init();

		void InitSkybox();
		void InitStorm();

		void SimulateGravity();

		void Update();

		void MoveStorm();

		void Draw();
		void DrawTransparent();

		void DrawShadowMap(LightId lightId);
	};
} // namespace RocketRace
