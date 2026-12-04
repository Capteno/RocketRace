#pragma once

namespace RocketRace
{
	class ImGuiManager
	{
	private:
		ImGuiManager() = default;
		~ImGuiManager() = default;

		ImGuiManager(const ImGuiManager&) = delete;
		ImGuiManager& operator=(const ImGuiManager&) = delete;

		ImGuiIO* io = nullptr;
	public:

		static ImGuiManager& GetInstance() noexcept {
			static ImGuiManager instance;
			return instance;
		}

		void Init();
		void Cleanup();
		void Draw();

		void ShowContactInfo();
		void ShowBonusMalusInfo();
		void ShowVehicleInfo();
		void ShowCameraInfo();
		void ShowOtherInfo() const;
		void ShowProfilerInfo();
		void ShowPostFXInfo();

		int nTimer = 0;
	};
} // namespace RocketRace
