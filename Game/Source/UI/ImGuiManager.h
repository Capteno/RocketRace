#pragma once

#include "Utils/Singleton.h"

namespace RocketRace
{
	class ImGuiManager : public Singleton<ImGuiManager>
	{
	private:
		ImGuiIO* io = nullptr;
	public:
		~ImGuiManager();

		void Init();
		void Draw();

		void ShowContactInfo();
		void ShowBonusMalusInfo();
		void ShowVehicleInfo();
		void ShowCameraInfo();
		void ShowOtherInfo() const;
		void ShowProfilerInfo();
		void ShowPostFXInfo();
	};
} // namespace RocketRace
