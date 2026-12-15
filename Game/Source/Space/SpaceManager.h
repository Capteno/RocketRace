#pragma once

#include "GameObject/GameObject.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Light/LightId.h"
#include "MeshObject/Skybox.h"
#include "Utils/Singleton.h"

#include <memory>

namespace RocketRace
{
	class SpaceManager : public Singleton<SpaceManager>
	{
	private:
		// Objets
		std::unique_ptr<Skybox> objectSkybox;
		std::unique_ptr<GameObject> storm;

		// Progression de la tempête : le niveau augmente à chaque changement d'hémisphère
		unsigned int level = 0;
		bool isStormHemisphereTop = true;

		void InitSkybox();
		void InitStorm();
		void MoveStorm();

	public:
		// ===== Cycle de vie =====
		void Init();
		void SimulateGravity();
		void Update();
		void RestartGame();
		void RestartLevel() noexcept
		{
			level = 1;
			VehicleManager::GetInstance().GetVehicle()->RestartLevel();
		}

		// ===== Rendu =====
		void Draw();
		void DrawTransparent();
		void DrawShadowMap(LightId lightId);

		// ===== Accesseurs =====
		float GetPercent();	// Distance en pourcentage entre le véhicule et la tempête
		GameObject* GetStorm() noexcept { return storm.get(); }
		bool IsStormHemisphereTop() const noexcept { return isStormHemisphereTop; }
		int GetCurrentLevel() const noexcept { return level; }
	};
} // namespace RocketRace
