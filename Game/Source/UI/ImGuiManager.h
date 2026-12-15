#pragma once

#include "Utils/Singleton.h"

namespace RocketRace
{
	class ImGuiManager : public Singleton<ImGuiManager>
	{
	private:
		ImGuiIO* io = nullptr;

		// Panneaux repliables de la fenêtre de debug, appelés par Draw
		void ShowContactInfo();
		void ShowBonusMalusInfo();
		void ShowVehicleInfo();
		void ShowCameraInfo();
		void ShowOtherInfo() const;
		void ShowProfilerInfo();
		void ShowPostFXInfo();

	public:
		// ===== Cycle de vie =====
		~ImGuiManager();

		void Init();
		void Draw();
	};
} // namespace RocketRace
