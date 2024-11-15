#pragma once

class ImGuiManager
{
private:
	ImGuiManager() = default;
	~ImGuiManager() = default;

	ImGuiManager(const ImGuiManager&) = delete;
	ImGuiManager& operator=(const ImGuiManager&) = delete;
public:

	static ImGuiManager& GetInstance() {
		static ImGuiManager instance;
		return instance;
	}

	void Init();
	void Cleanup();

	void Draw();

	int nTimer = 0;
};