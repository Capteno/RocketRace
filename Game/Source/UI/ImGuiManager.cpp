#include "stdafx.h"
#include "UI/ImGuiManager.h"

#include "Audio/AudioManager.h"
#include "Camera/Camera.h"
#include "Camera/CameraManager.h"
#include "Core/WindowsEngine.h"
#include "GameObject/Vehicle/Vehicle.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Light/LightId.h"
#include "Light/LightManager.h"
#include "PhysX/PhysXManager.h"
#include "Render/Frustum.h"
#include "Render/MeshManager.h"
#include "Render/PostFX/Bloom.h"
#include "Render/PostFX/FXAA.h"
#include "Render/PostFX/PostFXManager.h"
#include "Render/PostFX/RadialBlur.h"
#include "Space/PlanetManager.h"
#include "Space/SpaceManager.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"
#include "Utils/Profiler.h"
#include "Utils/Random.h"

#include <PxPhysicsAPI.h>

#include <cmath>
#include <string>
#include <utility>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ====================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE ===================================================================== //
	// ====================================================================================================================================================== //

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

		// Arrière-plan de la fenêtre semi-transparent
		ImGui::SetNextWindowBgAlpha(0.2f);
		ImGui::Begin("HUD", nullptr, 0);

		// ===== Statistiques =====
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

		// ===== Actions de debug =====
		if (ImGui::Button("Boost"))
			BonusMalusManager::GetInstance().Boost(BoostTier::Boost);

		if (ImGui::Button("SuperBoost"))
			BonusMalusManager::GetInstance().Boost(BoostTier::SuperBoost);

		if (ImGui::Button("ReplaceBonusMalus"))
			PlanetManager::GetInstance().GetBiomeWarm()->ReplaceBonusMalus();

		bool isPhysXDisabled = PhysXManager::GetInstance().IsPhysXDisabled();
		if (ImGui::Checkbox("PhysX Disabled !", &isPhysXDisabled))
			PhysXManager::GetInstance().SetPhysXDisabled(isPhysXDisabled);

		bool isMuted = AudioManager::GetInstance().IsMuted();
		if (ImGui::Checkbox("Mute", &isMuted))
		{
			AudioManager::GetInstance().OnMute();
		}

		// ===== Panneaux =====
		ShowContactInfo();
		ShowBonusMalusInfo();
		ShowProfilerInfo();
		ShowCameraInfo();
		ShowVehicleInfo();
		ShowPostFXInfo();
		ShowOtherInfo();

		// ===== Rendu =====
		ImGui::End();
		ImGui::Render();
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	}

	// ====================================================================================================================================================== //
	// ================================================================ PANNEAUX DE DEBUG =================================================================== //
	// ====================================================================================================================================================== //

	void ImGuiManager::ShowContactInfo()
	{
		if (ImGui::CollapsingHeader("Contact"))
		{
			ContactListener* contactListener = PhysXManager::GetInstance().GetContactListener();

			bool isStormContactEnabled = contactListener->IsStormContactEnabled();
			if (ImGui::Checkbox("Storm Contact", &isStormContactEnabled))
				contactListener->SetStormContactEnabled(isStormContactEnabled);

			bool isDeadZoneContactEnabled = contactListener->IsDeadZoneContactEnabled();
			if (ImGui::Checkbox("DeadZone Contact", &isDeadZoneContactEnabled))
				contactListener->SetDeadZoneContactEnabled(isDeadZoneContactEnabled);

			bool isPhysXDisabled = PhysXManager::GetInstance().IsPhysXDisabled();
			if (ImGui::Checkbox("PhysX Disabled", &isPhysXDisabled))
				PhysXManager::GetInstance().SetPhysXDisabled(isPhysXDisabled);
		}
	}

	void ImGuiManager::ShowBonusMalusInfo()
	{
		if (ImGui::CollapsingHeader("Bonus Malus"))
		{
			if (ImGui::Button("Resize"))
				BonusMalusManager::GetInstance().Resize();

			if (ImGui::Button("Pixel"))
				BonusMalusManager::GetInstance().Pixelation();

			if (ImGui::Button("Color"))
				BonusMalusManager::GetInstance().RainbowOutline();

			if (ImGui::Button("Night"))
				BonusMalusManager::GetInstance().Night();

			ImGui::Separator();

			if (ImGui::Button("Random"))
			{
				const int randomMalusCount = Random::Int(0, 99);

				if (randomMalusCount < 25)
				{
					//BonusMalusManager::GetInstance().Resize();
				}
				else if (randomMalusCount < 50)
				{
					BonusMalusManager::GetInstance().RainbowOutline();
				}
				else if (randomMalusCount < 75)
				{
					BonusMalusManager::GetInstance().Pixelation();
				}
				else if (randomMalusCount < 100)
				{
					BonusMalusManager::GetInstance().Night();
				}
			}
		}
	}

	void ImGuiManager::ShowVehicleInfo()
	{
		if (ImGui::CollapsingHeader("Vehicle"))
		{
			Vehicle* vehicle = VehicleManager::GetInstance().GetVehicle();

			PxTransform transform = vehicle->GetRigidDynamic()->getGlobalPose();
			ImGui::Text("Position : %.2f %.2f %.2f", transform.p.x, transform.p.y, transform.p.z);
			ImGui::Text("Rotation : %.2f %.2f %.2f %.2f", transform.q.x, transform.q.y, transform.q.z, transform.q.w);

			PxBounds3 bounds = vehicle->GetRigidDynamic()->getWorldBounds();
			ImGui::Text("Bounds : %.2f %.2f %.2f %.2f %.2f %.2f", bounds.minimum.x, bounds.minimum.y, bounds.minimum.z, bounds.maximum.x, bounds.maximum.y, bounds.maximum.z);

			PxVec3 velo = vehicle->GetRigidDynamic()->getLinearVelocity();
			ImGui::Text("Linear Velocity : %.2f %.2f %.2f", velo.x, velo.y, velo.z);

			float speed = vehicle->GetCurrentSpeed();
			ImGui::Text("Speed : %.2f", speed);

			PxVec3 veloAngleA = vehicle->GetRigidDynamic()->getAngularAcceleration();
			ImGui::Text("Angular Acceleration : %.2f %.2f %.2f", veloAngleA.x, veloAngleA.y, veloAngleA.z);

			PxReal veloAngleAM = vehicle->GetRigidDynamic()->getAngularAcceleration().magnitude();
			ImGui::Text("Angular Acceleration Magnitude : %.2f", veloAngleAM);

			PxReal veloAngleD = vehicle->GetRigidDynamic()->getAngularDamping();
			ImGui::Text("Angular Damping : %.2f", veloAngleD);

			PxVec3 veloAngleV = vehicle->GetRigidDynamic()->getAngularVelocity();
			ImGui::Text("Angular Velocity : %.2f %.2f %.2f", veloAngleV.x, veloAngleV.y, veloAngleV.z);

			PxReal veloAngleVM = vehicle->GetRigidDynamic()->getAngularVelocity().magnitude();
			ImGui::Text("Angular Velocity Magnitude : %.2f", veloAngleVM);

			int gear = vehicle->GetVehiclePX()->mEngineDriveState.gearboxState.currentGear;
			ImGui::Text("Gear : %i", gear);

			float rpm = vehicle->GetVehiclePX()->mEngineDriveState.engineState.rotationSpeed;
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
			bool isFrustumCullingVisible = CameraManager::GetInstance().IsFrustumCullingVisible();
			if (ImGui::Checkbox("See Frustrum Culling", &isFrustumCullingVisible))
				CameraManager::GetInstance().SetFrustumCullingVisible(isFrustumCullingVisible);

			bool isShadowMapVisible = LightManager::GetInstance().IsShadowMapVisible();
			if (ImGui::Checkbox("See Shadow Map", &isShadowMapVisible))
				LightManager::GetInstance().SetShadowMapVisible(isShadowMapVisible);

			Camera* currentCamera = CameraManager::GetInstance().GetCurrentCamera();
			XMVECTOR position = currentCamera->GetPosition();
			XMVECTOR direction = currentCamera->GetDirection();
			XMVECTOR up = currentCamera->GetUp();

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
			bool isFullScreen = WindowsEngine::GetInstance().IsFullScreen();
			ImGui::Text("FullScreen : %s", isFullScreen ? "true" : "false");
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
			bool isFXAAEnabled = PostFXManager::GetInstance().IsFXAAEnabled();
			if (ImGui::Checkbox("FXAA", &isFXAAEnabled))
				PostFXManager::GetInstance().SetFXAAEnabled(isFXAAEnabled);

			FXAA& fxaa = PostFXManager::GetInstance().GetFXAA();

			if (isFXAAEnabled)
			{
				ImGui::Separator();

				float fxaaContrastThreshold = fxaa.GetContrastThreshold();
				if (ImGui::SliderFloat("Contrast Threshold", &fxaaContrastThreshold, 0.0312f, 0.0833f))
					fxaa.SetContrastThreshold(fxaaContrastThreshold);

				float fxaaRelativeThreshold = fxaa.GetRelativeThreshold();
				if (ImGui::SliderFloat("Relative Threshold", &fxaaRelativeThreshold, 0.063f, 0.333f))
					fxaa.SetRelativeThreshold(fxaaRelativeThreshold);

				float fxaaSubpixelBlending = fxaa.GetSubpixelBlending();
				if (ImGui::SliderFloat("Subpixel Blending", &fxaaSubpixelBlending, 0.0f, 1.0f))
					fxaa.SetSubpixelBlending(fxaaSubpixelBlending);

				ImGui::Separator();
			}

			bool isBloomEnabled = PostFXManager::GetInstance().IsBloomEnabled();
			if (ImGui::Checkbox("Bloom", &isBloomEnabled))
				PostFXManager::GetInstance().SetBloomEnabled(isBloomEnabled);

			Bloom& bloom = PostFXManager::GetInstance().GetBloom();

			if (isBloomEnabled)
			{
				ImGui::Separator();

				float bloomIntensityHL = bloom.GetBloomIntensityHL();
				if (ImGui::SliderFloat("Bloom Intensity", &bloomIntensityHL, 0.0f, 5.0f))
					bloom.SetBloomIntensityHL(bloomIntensityHL);

				float bloomIntensityRL = bloom.GetBloomIntensityRL();
				if (ImGui::SliderFloat("Bloom Intensity RL", &bloomIntensityRL, 0.0f, 5.0f))
					bloom.SetBloomIntensityRL(bloomIntensityRL);

				int blurRadius = bloom.GetBlurRadius();
				if (ImGui::SliderInt("Blur Radius", &blurRadius, 1, 50))
					bloom.SetBlurRadius(blurRadius);

				ImGui::Separator();
			}

			bool isPixelationEnabled = PostFXManager::GetInstance().IsPixelationEnabled();
			if (ImGui::Checkbox("Pixelation", &isPixelationEnabled))
				PostFXManager::GetInstance().SetPixelationEnabled(isPixelationEnabled);

			bool isDistortionEnabled = PostFXManager::GetInstance().IsDistortionEnabled();
			if (ImGui::Checkbox("Distortion", &isDistortionEnabled))
				PostFXManager::GetInstance().SetDistortionEnabled(isDistortionEnabled);

			bool isRadialBlurEnabled = PostFXManager::GetInstance().IsRadialBlurEnabled();
			if (ImGui::Checkbox("Radial Blur", &isRadialBlurEnabled))
				PostFXManager::GetInstance().SetRadialBlurEnabled(isRadialBlurEnabled);

			RadialBlur& radialBlur = PostFXManager::GetInstance().GetRadialBlur();

			if (isRadialBlurEnabled)
			{
				ImGui::Separator();

				float blurLevel = radialBlur.GetBlurLevel();
				if (ImGui::SliderFloat("Blur level", &blurLevel, 0.0f, 10.0f))
					radialBlur.SetBlurLevel(blurLevel);

				ImGui::Separator();
			}

			bool isCursedRadialBlurEnabled = PostFXManager::GetInstance().IsCursedRadialBlurEnabled();
			if (ImGui::Checkbox("Cursed Radial Blur", &isCursedRadialBlurEnabled))
				PostFXManager::GetInstance().SetCursedRadialBlurEnabled(isCursedRadialBlurEnabled);

			bool isRainbowOutlineEnabled = PostFXManager::GetInstance().IsRainbowOutlineEnabled();
			if (ImGui::Checkbox("Rainbow Outline", &isRainbowOutlineEnabled))
				PostFXManager::GetInstance().SetRainbowOutlineEnabled(isRainbowOutlineEnabled);
		}
	}
} // namespace RocketRace
