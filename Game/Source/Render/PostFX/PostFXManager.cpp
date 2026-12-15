#include "stdafx.h"
#include "Render/PostFX/PostFXManager.h"

#include "Core/WindowsEngine.h"
#include "Render/PostFX/Bloom.h"
#include "Render/PostFX/FXAA.h"
#include "Render/PostFX/RadialBlur.h"
#include "Render/PostFX/RainbowOutline.h"
#include "Render/PostFX/SimplePostFX.h"
#include "Utils/Constants.h"

#include <memory>

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void PostFXManager::Init()
	{
		device = WindowsEngine::GetInstance().GetDevice();
		d3dDevice = device->GetD3DDevice();

		finishingPostFX = std::make_unique<SimplePostFX>("FinishingPostFX");

		pixelation			= std::make_unique<SimplePostFX>("Pixelation");
		distortion			= std::make_unique<SimplePostFX>("Distortion");
		radialBlur			= std::make_unique<RadialBlur>();
		cursedRadialBlur	= std::make_unique<SimplePostFX>("CursedRadialBlur");
		rainbowOutline		= std::make_unique<RainbowOutline>();
		bloom				= std::make_unique<Bloom>();
		fxaa				= std::make_unique<FXAA>();

		UpdateSize(device->GetWidth(), device->GetHeight());
	}

	void PostFXManager::UpdateSize(int width, int height)
	{
		rainbowOutline->UpdateSize();
		bloom->UpdateSize();

		targetA.Create(d3dDevice, width, height);
		targetB.Create(d3dDevice, width, height);
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RENDU ======================================================================= //
	// ==================================================================================================================================================== //

	void PostFXManager::BeginRenderPostFX()
	{
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		ID3D11RenderTargetView* postFXRTV = GetTargetRTV();

		immediateContext->ClearRenderTargetView(postFXRTV, CLEAR_COLOR);

		ID3D11DepthStencilView* depthStencilView = device->GetDepthStencilView();
		immediateContext->ClearDepthStencilView(depthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);

		immediateContext->OMSetRenderTargets(1, &postFXRTV, depthStencilView);
	}

	void PostFXManager::EndRenderPostFX()
	{
		SwapTargets();

		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		ID3D11RenderTargetView* renderTargetView = device->GetRenderTargetView();
		ID3D11DepthStencilView* depthStencilView = device->GetDepthStencilView();

		finishingPostFX->DrawTo(renderTargetView);	// couvre tout l'écran : pas besoin de l'effacer avant

		// La suite (minicarte, interface) dessine à l'écran avec un tampon de profondeur vide
		immediateContext->OMSetRenderTargets(1, &renderTargetView, depthStencilView);
		immediateContext->ClearDepthStencilView(depthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);
	}

	void PostFXManager::Apply()
	{
		if (isBloomEnabled)
		{
			SwapTargets();
			bloom->Draw();
		}

		if (isPixelationEnabled)
		{
			SwapTargets();
			pixelation->Draw();
		}

		if (isDistortionEnabled)
		{
			SwapTargets();
			distortion->Draw();
		}

		if (isRadialBlurEnabled || radialBlur->GetBlurLevel() > 0.0)
		{
			SwapTargets();
			radialBlur->Draw();
		}

		if (isCursedRadialBlurEnabled)
		{
			SwapTargets();
			cursedRadialBlur->Draw();
		}

		if (isRainbowOutlineEnabled)
		{
			SwapTargets();
			rainbowOutline->Draw();
		}

		if (isFXAAEnabled)
		{
			SwapTargets();
			fxaa->Draw();
		}
	}
} // namespace RocketRace