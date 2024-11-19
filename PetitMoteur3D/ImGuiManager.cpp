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
	ImGui::SetNextWindowBgAlpha(0.2f); // Rendre l'arrière-plan de la fenêtre transparent
	ImGui::Begin("HUD", nullptr, 0);
	//ImGui::SetWindowFontScale(2); 
	ImGui::Text("Appels WM_TIMER : %i ", nTimer);


	// Vehicle
	Vehicle* pVehicle = VehicleManager::GetInstance().GetVehicle();
	PxTransform transform = pVehicle->GetRigidDynamic()->getGlobalPose();

	ImGui::Text("Position : %.2f %.2f %.2f", transform.p.x, transform.p.y, transform.p.z);
	ImGui::Text("Rotation : %.2f %.2f %.2f %.2f", transform.q.x, transform.q.y, transform.q.z, transform.q.w);

	PxBounds3 bounds = pVehicle->GetRigidDynamic()->getWorldBounds();

	ImGui::Text("Bounds : %.2f %.2f %.2f %.2f %.2f %.2f", bounds.minimum.x, bounds.minimum.y, bounds.minimum.z, bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);

	PxVec3 velo = pVehicle->GetRigidDynamic()->getGlobalPose().q.getBasisVector2();
	velo = velo.getNormalized();

	ImGui::Text("Linear Velocity : %.2f %.2f %.2f", velo.x, velo.y, velo.z);

	


	for (int i = 1; i < 5; i++) {
		PxShape* shape;
		pVehicle->GetRigidDynamic()->getShapes(&shape, 1, i);
		PxVec3 dirWheel = shape->getLocalPose().q.getBasisVector0();
		PxVec3 posWheel = shape->getLocalPose().p;
		if (i == 0) ImGui::Text("Body : %.2f %.2f %.2f", i, -dirWheel.x, dirWheel.y, dirWheel.z);
		else {
			ImGui::Text("WheelPos %i : %.2f %.2f %.2f", i, -posWheel.x, posWheel.y, posWheel.z);
			ImGui::Text("Wheel %i : %.2f %.2f %.2f", i, -dirWheel.x, dirWheel.y, dirWheel.z);
		}
	}

	for (int i = 1; i < 3; i++) {
		PxShape* shape;
		pVehicle->GetRigidDynamic()->getShapes(&shape, 1, i);
		PxVec3 dirWheel = shape->getLocalPose().q.getBasisVector1();
		if (i == 0) ImGui::Text("Body : %.2f %.2f %.2f", i, -dirWheel.x, dirWheel.y, dirWheel.z);
		else ImGui::Text("Wheel %i : %.2f %.2f %.2f", i, -dirWheel.x, dirWheel.y, dirWheel.z);
	}

	for (int i = 1; i < 3; i++) {
		PxShape* shape;
		pVehicle->GetRigidDynamic()->getShapes(&shape, 1, i);
		PxVec3 dirWheel = shape->getLocalPose().q.getBasisVector2();
		if (i == 0) ImGui::Text("Body : %.2f %.2f %.2f", i, -dirWheel.x, dirWheel.y, dirWheel.z);
		else ImGui::Text("Wheel %i : %.2f %.2f %.2f", i, -dirWheel.x, dirWheel.y, dirWheel.z);
	}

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