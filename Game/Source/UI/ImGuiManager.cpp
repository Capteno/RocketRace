#include "stdafx.h"
#include "UI/ImGuiManager.h"

#include "Camera/Camera.h"
#include "Camera/CameraManager.h"
#include "Core/WindowsEngine.h"
#include "Effects/PostFX/Bloom.h"
#include "Effects/PostFX/FXAA.h"
#include "Effects/PostFX/RadialBlur.h"
#include "GameObject/Vehicle/Vehicle.h"
#include "Utils/Constants.h"
#include "Utils/Profiler.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <cmath>
#include <cstdlib>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	ImGuiManager::~ImGuiManager()
	{
		if (ImGui::GetCurrentContext())
		{
			ImGui_ImplDX11_Shutdown();
			ImGui_ImplWin32_Shutdown();
			ImGui::DestroyContext();
		}
	}

	void ImGuiManager::Init()
	{
		WindowsEngine* windowsEngine = &WindowsEngine::GetInstance();

		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		io = &ImGui::GetIO();
		// imgui.ini dans %LOCALAPPDATA%\RocketRace ; ImGui attend de l'UTF-8 et garde le pointeur, d'où le static
		static const std::u8string iniFile = (UserDataDir() / L"imgui.ini").u8string();
		io->IniFilename = reinterpret_cast<const char*>(iniFile.c_str());
		ImGui_ImplWin32_Init(windowsEngine->GetHWND());
		ImGui_ImplDX11_Init(windowsEngine->GetDevice()->GetD3DDevice(), windowsEngine->GetDevice()->GetImmediateContext());
		ImGui::StyleColorsDark();
		ImGuiStyle& style = ImGui::GetStyle();
		style.Colors[ImGuiCol_Header]			= ImVec4(0.16f, 0.29f, 0.47f, 0.5f);
		style.Colors[ImGuiCol_HeaderHovered]	= ImVec4(0.16f, 0.29f, 0.47f, 0.8f);
		style.Colors[ImGuiCol_HeaderActive]		= ImVec4(0.16f, 0.29f, 0.47f, 1.0f);
	}

	void ImGuiManager::Draw()
	{
		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		ImGui::SetNextWindowBgAlpha(0.2f); // Rendre l'arrière-plan de la fenêtre transparent
		ImGui::Begin("HUD", nullptr, 0);

		const int meshesLoaded = static_cast<int> (MeshManager::GetInstance().Count());
		ImGui::Text("Meshes loaded : %i", meshesLoaded);

		ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io->Framerate, io->Framerate);

		const float angle = (1 - std::expf((1 - SpaceManager::GetInstance().GetCurrentLevel()) * LAMBDA)) * (MAX_SPEED_STORM - MIN_SPEED_STORM) + MIN_SPEED_STORM;
		ImGui::Text("Angle : %.8f", angle * 100000);

		const float angleMax = MAX_SPEED_STORM;
		ImGui::Text("AngleMax : %.8f", angleMax * 100000);

		const int level = SpaceManager::GetInstance().GetCurrentLevel();
		ImGui::Text("Level : %i", level);

		const float percent = SpaceManager::GetInstance().GetPercent();
		ImGui::Text("Percent : %.2f", percent);

		if (ImGui::Button("Boost"))
			BonusMalusManager::GetInstance().Boost();

		if (ImGui::Button("SuperBoost"))
			BonusMalusManager::GetInstance().SuperBoost();

		bool PhysXDisabled = PhysXManager::GetInstance().GetPhysXDisabled();
		if (ImGui::Checkbox("PhysX Disabled !", &PhysXDisabled))
			PhysXManager::GetInstance().SetPhysXDisabled(PhysXDisabled);

		bool bMute = AudioManager::GetInstance().GetMute();
		if (ImGui::Checkbox("Mute", &bMute))
		{
			AudioManager::GetInstance().OnMute();
		}

		ShowContactInfo();
		ShowBonusMalusInfo();
		ShowProfilerInfo();
		ShowCameraInfo();
		ShowVehicleInfo();
		ShowPostFXInfo();
		ShowOtherInfo();

		ImGui::End();
		ImGui::Render();
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	}

	void ImGuiManager::ShowContactInfo()
	{
		if (ImGui::CollapsingHeader("Contact"))
		{
			HandleContact* handleContact = PhysXManager::GetInstance().GetHandleContact();

			bool stormContact = handleContact->GetStormContact();
			if (ImGui::Checkbox("Storm Contact", &stormContact))
				handleContact->SetStormContact(stormContact);

			bool deadZoneContact = handleContact->GetDeadZoneContact();
			if (ImGui::Checkbox("DeadZone Contact", &deadZoneContact))
				handleContact->SetDeadZoneContact(deadZoneContact);

			bool PhysXDisabled = PhysXManager::GetInstance().GetPhysXDisabled();
			if (ImGui::Checkbox("PhysX Disabled", &PhysXDisabled))
				PhysXManager::GetInstance().SetPhysXDisabled(PhysXDisabled);
		}
	}

	void ImGuiManager::ShowBonusMalusInfo()
	{
		if (ImGui::CollapsingHeader("Bonus Malus"))
		{
			if (ImGui::Button("Resize"))
				BonusMalusManager::GetInstance().Resize();

			if (ImGui::Button("Pixel"))
				BonusMalusManager::GetInstance().Pixelisation();

			if (ImGui::Button("Color"))
				BonusMalusManager::GetInstance().ColorEffect();

			if (ImGui::Button("Night"))
				BonusMalusManager::GetInstance().Night();

			ImGui::Separator();

			if (ImGui::Button("Random")) {

				const int nbRandomMalus = std::rand() % 100;

				if (nbRandomMalus < 25) {
					//BonusMalusManager::GetInstance().Resize();
				}
				else if (nbRandomMalus < 50) {
					BonusMalusManager::GetInstance().ColorEffect();
				}
				else if (nbRandomMalus < 75) {
					BonusMalusManager::GetInstance().Pixelisation();
				}
				else if (nbRandomMalus < 100) {
					BonusMalusManager::GetInstance().Night();
				}
			}
		}
	}

	void ImGuiManager::ShowVehicleInfo()
	{
		if (ImGui::CollapsingHeader("Vehicle"))
		{
			// Vehicle
			Vehicle* pVehicle = VehicleManager::GetInstance().GetVehicle();

			PxTransform transform = pVehicle->GetRigidDynamic()->getGlobalPose();
			ImGui::Text("Position : %.2f %.2f %.2f", transform.p.x, transform.p.y, transform.p.z);
			ImGui::Text("Rotation : %.2f %.2f %.2f %.2f", transform.q.x, transform.q.y, transform.q.z, transform.q.w);

			PxBounds3 bounds = pVehicle->GetRigidDynamic()->getWorldBounds();
			ImGui::Text("Bounds : %.2f %.2f %.2f %.2f %.2f %.2f", bounds.minimum.x, bounds.minimum.y, bounds.minimum.z, bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);

			PxVec3 velo = pVehicle->GetRigidDynamic()->getLinearVelocity();
			ImGui::Text("Linear Velocity : %.2f %.2f %.2f", velo.x, velo.y, velo.z);

			float speed = pVehicle->GetCurrentSpeed();
			ImGui::Text("Speed : %.2f", speed);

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

			const float percent = 1 - SpaceManager::GetInstance().GetPercent();
			ImGui::Text("Percent : %.2f", percent);

			const PxReal friction = VehicleManager::GetInstance().GetVehicle()->GetDefaultMaterialFriction();
			ImGui::Text("Friction : %.2f", friction);
		}
	}

	void ImGuiManager::ShowCameraInfo()
	{
		if (ImGui::CollapsingHeader("Camera"))
		{
			bool seeFrustumCulling = CameraManager::GetInstance().GetSeeFrustumCulling();
			if (ImGui::Checkbox("See Frustrum Culling", &seeFrustumCulling))
				CameraManager::GetInstance().SetSeeFrustumCulling(seeFrustumCulling);

			bool seeShadowMap = LightManager::GetInstance().GetSeeShadowMap();
			if (ImGui::Checkbox("See Shadow Map", &seeShadowMap))
				LightManager::GetInstance().SetSeeShadowMap(seeShadowMap);

			Camera* pCurrentCamera = CameraManager::GetInstance().GetCurrentCamera();
			XMVECTOR position = pCurrentCamera->GetPosition();
			XMVECTOR direction = pCurrentCamera->GetDirection();
			XMVECTOR up = pCurrentCamera->GetUp();

			ImGui::Text("Position : %.2f %.2f %.2f", XMVectorGetX(position), XMVectorGetY(position), XMVectorGetZ(position));
			ImGui::Text("Direction : %.2f %.2f %.2f", XMVectorGetX(direction), XMVectorGetY(direction), XMVectorGetZ(direction));
			ImGui::Text("Up : %.2f %.2f %.2f", XMVectorGetX(up), XMVectorGetY(up), XMVectorGetZ(up));

			// Liste des vues, construite une fois à partir des enums : libellés et ordre toujours à jour
			static const std::vector<std::pair<const char*, DebugView>> views = [] {
				std::vector<std::pair<const char*, DebugView>> list{ { "Current", CurrentView{} } };
				for (size_t i = 0; i < cameraTypeCount; ++i)
				{
					const CameraType cameraType = static_cast<CameraType>(i);
					list.emplace_back(ToString(cameraType), cameraType);
				}
				for (size_t i = 0; i < lightCount; ++i)
				{
					const LightId lightId = static_cast<LightId>(i);
					list.emplace_back(ToString(lightId), lightId);
				}
				list.emplace_back("MiniMap", MiniMapView{});
				return list;
			}();
			static size_t selectedView = 0;

			if (ImGui::BeginCombo("View", views[selectedView].first))
			{
				for (size_t n = 0; n < views.size(); ++n)
				{
					const bool isSelected = (selectedView == n);
					if (ImGui::Selectable(views[n].first, isSelected))
						selectedView = n;

					if (isSelected)
						ImGui::SetItemDefaultFocus();
				}
				ImGui::EndCombo();
			}
			CameraManager::GetInstance().SetDebugView(views[selectedView].second);

			const XMMATRIX matViewProj = CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj();
			XMVECTOR frustumCorners[8];
			GetFrustumCorners(matViewProj, frustumCorners);

			ImGui::Text("Frustum Corners :");
			for (int i = 0; i < 8; i++)
			{
				XMFLOAT4 corner;
				XMStoreFloat4(&corner, frustumCorners[i]);
				ImGui::Text("Corner %i : %.2f %.2f %.2f %.2f", i, corner.x, corner.y, corner.z, corner.w);
			}
		}
	}

	void ImGuiManager::ShowOtherInfo() const
	{
		if (ImGui::CollapsingHeader("Autres"))
		{
			bool bFullScreen = WindowsEngine::GetInstance().GetFullScreenState();
			ImGui::Text("FullScreen : %s", bFullScreen ? "true" : "false");
		}
	}

	void ImGuiManager::ShowProfilerInfo()
	{
		if (ImGui::CollapsingHeader("Profiler"))
		{
			for (auto pair : Profiler::GetInstance().GetDurations())
			{
				std::string id = pair.first;
				float duration = pair.second;
				ImGui::Text("%s : %.2f ms", id.c_str(), duration);
			}
		}
	}

	void ImGuiManager::ShowPostFXInfo()
	{
		if (ImGui::CollapsingHeader("PostFX"))
		{
			bool bFXAA = PostFXManager::GetInstance().GetFXAA();
			if (ImGui::Checkbox("FXAA", &bFXAA))
				PostFXManager::GetInstance().SetFXAA(bFXAA);

			std::unique_ptr<FXAA>& pFXAA = PostFXManager::GetInstance().GetFXAAPostFX();

			if (bFXAA)
			{
				ImGui::Separator();

				float fxaaContrastThreshold = pFXAA.get()->GetContrastThreshold();
				if (ImGui::SliderFloat("Contrast Threshold", &fxaaContrastThreshold, 0.0312f, 0.0833f))
					pFXAA.get()->SetContrastThreshold(fxaaContrastThreshold);

				float fxaaRelativeThreshold = pFXAA.get()->GetRelativeThreshold();
				if (ImGui::SliderFloat("Relative Threshold", &fxaaRelativeThreshold, 0.063f, 0.333f))
					pFXAA.get()->SetRelativeThreshold(fxaaRelativeThreshold);

				float fxaaSubpixelBlending = pFXAA.get()->GetSubpixelBlending();
				if (ImGui::SliderFloat("Subpixel Blending", &fxaaSubpixelBlending, 0.0f, 1.0f))
					pFXAA.get()->SetSubpixelBlending(fxaaSubpixelBlending);

				ImGui::Separator();
			}

			bool bBlooom = PostFXManager::GetInstance().GetBloom();
			if (ImGui::Checkbox("Bloom", &bBlooom))
				PostFXManager::GetInstance().SetBloom(bBlooom);

			std::unique_ptr<Bloom>& pBloom = PostFXManager::GetInstance().GetBloomPostFX();

			if (bBlooom)
			{
				ImGui::Separator();

				float bloomIntensityHL = pBloom.get()->GetBloomIntensityHL();
				if (ImGui::SliderFloat("Bloom Intensity", &bloomIntensityHL, 0.0f, 5.0f))
					pBloom.get()->SetBloomIntensityHL(bloomIntensityHL);

				float bloomIntensityRL = pBloom.get()->GetBloomIntensityRL();
				if (ImGui::SliderFloat("Bloom Intensity RL", &bloomIntensityRL, 0.0f, 5.0f))
					pBloom.get()->SetBloomIntensityRL(bloomIntensityRL);

				int BlurRadius = pBloom.get()->GetBlurRadius();
				if (ImGui::SliderInt("Blur Radius", &BlurRadius, 1, 50))
					pBloom.get()->SetBlurRadius(BlurRadius);

				ImGui::Separator();
			}

			bool bPixelisation = PostFXManager::GetInstance().GetPixelisation();
			if (ImGui::Checkbox("Pixelisation", &bPixelisation))
				PostFXManager::GetInstance().SetPixelisation(bPixelisation);

			bool bDistortion = PostFXManager::GetInstance().GetDistortion();
			if (ImGui::Checkbox("Distortion", &bDistortion))
				PostFXManager::GetInstance().SetDistortion(bDistortion);

			bool bRadialBlur = PostFXManager::GetInstance().GetRadialBlur();
			if (ImGui::Checkbox("Radial Blur", &bRadialBlur))
				PostFXManager::GetInstance().SetRadialBlur(bRadialBlur);

			std::unique_ptr<RadialBlur>& pRadialBlur = PostFXManager::GetInstance().GetRadialBlurPostFX();

			if (bRadialBlur)
			{
				ImGui::Separator();

				float blurLevel = pRadialBlur.get()->GetBlurLevel();
				if (ImGui::SliderFloat("Blur level", &blurLevel, 0.0f, 10.0f))
					pRadialBlur.get()->SetBlurLevel(blurLevel);

				ImGui::Separator();
			}

			bool bCursedRadialBlur = PostFXManager::GetInstance().GetCursedRadialBlur();
			if (ImGui::Checkbox("Cursed Radial Blur", &bCursedRadialBlur))
				PostFXManager::GetInstance().SetCursedRadialBlur(bCursedRadialBlur);

			bool bInvColor = PostFXManager::GetInstance().GetInvColor();
			if (ImGui::Checkbox("Invert Color", &bInvColor))
				PostFXManager::GetInstance().SetInvColor(bInvColor);
		}
	}
} // namespace RocketRace
