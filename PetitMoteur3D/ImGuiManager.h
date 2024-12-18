#pragma once

class ImGuiManager
{
private:
	ImGuiManager() = default;
	~ImGuiManager() = default;

	ImGuiManager(const ImGuiManager&) = delete;
	ImGuiManager& operator=(const ImGuiManager&) = delete;

	ImGuiIO* io;
public:

	static ImGuiManager& GetInstance() {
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
	void ShowAutresInfo();
	void ShowProfilerInfo();
	void ShowPostFXInfo();

	int nTimer = 0;
};