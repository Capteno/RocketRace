#include "stdafx.h"
#include "ImGuiManager.h"
#include "MoteurWindows.h"

void ImGuiManager::Init()
{
	MoteurWindows* moteurWindows = &MoteurWindows::GetInstance();

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	ImGui_ImplWin32_Init(moteurWindows->GetHWND());
	ImGui_ImplDX11_Init(moteurWindows->GetDispositif()->GetD3DDevice(), moteurWindows->GetDispositif()->GetImmediateContext());
	ImGui::StyleColorsDark();
}

void ImGuiManager::Cleanup()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

void ImGuiManager::Draw()
{
	//if (!is_paused) {
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
	ImGui::SetNextWindowBgAlpha(0.0f); // Rendre l'arrière-plan de la fenêtre transparent
	ImGui::SetNextWindowPos(ImVec2(10, 10)); // Positionner la fenêtre (par exemple, en haut à gauche)
	ImGui::SetNextWindowSize(ImVec2(1000, 1000));
	ImGui::Begin("HUD", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBackground);
	//ImGui::SetWindowFontScale(2); 
	ImGui::Text("Appels WM_TIMER : %i ", nTimer);
	// Fin de la fenêtre
	ImGui::End();
	ImGui::Render();
	//}
	//else {
	//	ImGui_ImplDX11_NewFrame();
	//	ImGui_ImplWin32_NewFrame();
	//	ImGui::NewFrame();
	//	ImVec2 center = ImGui::GetMainViewport()->GetCenter();
	//	ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
	//	ImGui::SetNextWindowSize(ImVec2(, 0));
	//	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.7, 0.7, 0.7, 0.5));
	//	ImGui::Begin("Pause Menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

	//	ImGui::PopStyleColor();
	//	ImGui::SetWindowFontScale(3);
	//	//ImGuiStyle& style = ImGui::GetStyle();

	//	//float size = ImGui::CalcTextSize("MENU PAUSE").x + style.FramePadding.x * 2.0f;
	//	//float avail = ImGui::GetContentRegionAvail().x;
	//	//float off = (avail - size) * 0.5; //0.5 pour centrer
	//	//if (off > 0.0f)
	//	//	ImGui::SetCursorPosX(ImGui::GetCursorPosX() + off);

	//	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(0, 0, 0, 255));
	//	ImGui::Text("MENU PAUSE");
	//	ImGui::PopStyleColor();
	//	if (ImGui::Button("RESUME")) {
	//		is_paused = false;
	//		Chronometer::GetInstance().Resume();
	//	}
	//	if (ImGui::Button("RESTART")) {
	//		PhysXManager::GetInstance().RespawnVehicle();
	//		is_paused = false;
	//	}
	//	ImGui::End();
	//	ImGui::Render();
	//}
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}