#include "stdafx.h"
#include "ImGuiManager.h"
#include "MoteurWindows.h"

void ImGuiManager::Init()
{
	MoteurWindows* moteurWindows = &MoteurWindows::GetInstance();

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	io = &ImGui::GetIO();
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

	PxVec3 velo = pVehicle->GetRigidDynamic()->getLinearVelocity();

	ImGui::Text("Linear Velocity : %.2f %.2f %.2f", velo.x, velo.y, velo.z);



	PxVec3 veloAngleA = pVehicle->GetRigidDynamic()->getAngularAcceleration();
	ImGui::Text("Angular Acceleration : %.2f %.2f %.2f", veloAngleA.x, veloAngleA.y, veloAngleA.z);

	PxReal veloAngleAM = pVehicle->GetRigidDynamic()->getAngularAcceleration().magnitude();
	ImGui::Text("Angular Acceleration Magnitude : %.2f", veloAngleAM);

	PxReal veloAngleD = pVehicle->GetRigidDynamic()->getAngularDamping();
	ImGui::Text("Angular Damping : %.2f", veloAngleD);

	PxVec3 veloAngleV = pVehicle->GetRigidDynamic()->getAngularVelocity();
	ImGui::Text("Angular Velocity : %.2f %.2f %.2f", veloAngleV.x, veloAngleV.y, veloAngleV.z);

	PxReal veloAngleVM = pVehicle->GetRigidDynamic()->getAngularVelocity().magnitude();
	ImGui::Text("Angular Velocity Magnitude : %.2f", veloAngleVM);

	int gear = pVehicle->GetVehiclePX()->mEngineDriveState.gearboxState.currentGear;
	ImGui::Text("Gear : %i", gear);

	float rpm = pVehicle->GetVehiclePX()->mEngineDriveState.engineState.rotationSpeed;
	ImGui::Text("RPM : %.2f", rpm);

	pVehicle->GetVehiclePX()->mEngineDriveParams.autoboxParams.downRatios;

	bool seeFrustrumCulling = CameraManager::GetInstance().GetSeeFrustrumCulling();
	if (ImGui::Checkbox("See Frostrum Culling", &seeFrustrumCulling))
		CameraManager::GetInstance().SetSeeFrustrumCulling(seeFrustrumCulling);

	bool seeShadowMap = LightManager::GetInstance().GetSeeShadowMap();
	if (ImGui::Checkbox("See Shadow Map", &seeShadowMap))
		LightManager::GetInstance().SetSeeShadowMap(seeShadowMap);

	static int selected_item = 0;
	const char* items[] = { "Current", "Free", "Level", "First", "Third", "Back", "Sun", "Moon", "MiniMap"};
	const int items_count = IM_ARRAYSIZE(items);

	if (ImGui::BeginCombo("View", items[selected_item]))
	{
		for (int n = 0; n < items_count; n++)
		{
			const bool is_selected = (selected_item == n);
			if (ImGui::Selectable(items[n], is_selected))
				selected_item = n;

			if (is_selected)
				ImGui::SetItemDefaultFocus();
		}
		ImGui::EndCombo();
	}
	CameraManager::GetInstance().SetSelectedView(static_cast<SSelectedView::Enum>(selected_item));



	XMMATRIX matViewProj = CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();

	XMVECTOR frustumCorners[8];
	GetFrustumCorners(matViewProj, frustumCorners);

	ImGui::Text("Frustum Corners :");
	for (int i = 0; i < 8; i++)
	{
		XMFLOAT4 corner;
		XMStoreFloat4(&corner, frustumCorners[i]);
		ImGui::Text("Corner %i : %.2f %.2f %.2f %.2f", i, corner.x, corner.y, corner.z, corner.w);
	}



	ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io->Framerate, io->Framerate);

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