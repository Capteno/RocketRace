#include "stdafx.h"
#include "Render/FrameRenderer.h"

#include "Core/WindowsEngine.h"
#include "Device/DeviceD3D11.h"
#include "Gameplay/BonusMalusManager.h"
#include "Light/LightId.h"
#include "Particle/ParticleManager.h"
#include "Render/PostFX/PostFXManager.h"
#include "Space/SpaceManager.h"
#include "UI/ImGuiManager.h"
#include "UI/LoadingScreen.h"
#include "UI/UIManager.h"
#include "Utils/Constants.h"
#include "Utils/Profiler.h"

namespace RocketRace
{
	// Changements d'état D3D encadrant chaque passe de rendu
	namespace
	{
		// ===== Shadow maps =====
		void BeginRenderShadowMaps(DeviceD3D11& device) {
			device.SetViewPort(SHADOW_MAP_SIZE, SHADOW_MAP_SIZE);
			device.DisableClipping();
		}

		void MidRenderShadowMaps(DeviceD3D11& device, LightId lightId) {
			ID3D11DeviceContext* immediateContext = device.GetImmediateContext();
			ID3D11DepthStencilView* shadowMapDSV = device.GetShadowMapDSV(lightId);

			immediateContext->ClearDepthStencilView(shadowMapDSV, D3D11_CLEAR_DEPTH, 1.0f, 0);
			immediateContext->OMSetRenderTargets(0, nullptr, shadowMapDSV);
		}

		void EndRenderShadowMaps(DeviceD3D11& device) {
			device.SetViewPort(device.GetWidth(), device.GetHeight());
			device.EnableClipping();
		}

		// ===== Transparents =====
		void BeginRenderTransparent(DeviceD3D11& device) {
			device.EnableAlphaBlend();
			device.DisableDepthBuffer();
		}

		void EndRenderTransparent(DeviceD3D11& device) {
			device.DisableAlphaBlend();
			device.EnableDepthBuffer();
		}

		// ===== Minimap =====
		void BeginRenderMiniMap(DeviceD3D11& device) {
			device.SetViewPort(static_cast<int>(device.GetHeight() / 2.75f), static_cast<int>(device.GetHeight() / 2.75f));
		}

		void EndRenderMiniMap(DeviceD3D11& device) {
			device.SetViewPort(device.GetWidth(), device.GetHeight());
		}
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RENDU ======================================================================= //
	// ==================================================================================================================================================== //

	void FrameRenderer::Render(GameState gameState) {
		PROFILE("RENDER");

		// ===== Écran de chargement =====
		if (gameState == GameState::Loading) {
			LoadingScreen::GetInstance().Draw();
			return;
		}

		DeviceD3D11& device = *WindowsEngine::GetInstance().GetDevice();

		if (gameState == GameState::Game || gameState == GameState::Pause || gameState == GameState::Countdown) {

			// ===== Shadow maps =====
			BeginRenderShadowMaps(device);

			// Les phares ne projettent d'ombre que la nuit
			const bool isNight = BonusMalusManager::GetInstance().IsNight();

			for (size_t i = 0; i < lightCount; ++i)
			{
				const LightId lightId = static_cast<LightId>(i);
				MidRenderShadowMaps(device, lightId);
				if (!IsHeadlight(lightId) || isNight) {
					SpaceManager::GetInstance().DrawShadowMap(lightId);
				}
			}

			EndRenderShadowMaps(device);
		}

		// ===== Scène et post-traitements =====
		PostFXManager::GetInstance().BeginRenderPostFX();

		if (gameState == GameState::Game || gameState == GameState::Pause || gameState == GameState::Countdown) {
			SpaceManager::GetInstance().Draw();

			// ===== Transparents =====
			BeginRenderTransparent(device);
			SpaceManager::GetInstance().DrawTransparent();
			ParticleManager::GetInstance().Render();
			EndRenderTransparent(device);

			PostFXManager::GetInstance().Apply();
		}

		PostFXManager::GetInstance().EndRenderPostFX();

		if (gameState == GameState::Game || gameState == GameState::Pause || gameState == GameState::Countdown) {
			// ===== Minimap =====
			BeginRenderMiniMap(device);
			UIManager::GetInstance().UpdateMiniMap();
			EndRenderMiniMap(device);
		}

		// ===== Interface =====
		UIManager::GetInstance().Render();
#ifdef _DEBUG
		ImGuiManager::GetInstance().Draw();	// fenêtre de debug, absente en Release
#endif
	}
} // namespace RocketRace
