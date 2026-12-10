#include "stdafx.h"
#include "Effects/PostFX/PostFXManager.h"

#include "Core/WindowsEngine.h"
#include "Effects/PostFX/Bloom.h"
#include "Effects/PostFX/ColorEffect.h"
#include "Effects/PostFX/FXAA.h"
#include "Effects/PostFX/NoParamPostFX.h"
#include "Effects/PostFX/RadialBlur.h"
#include "resource.h"
#include "Utils/Constants.h"

#include <memory>

namespace RocketRace
{
	void PostFXManager::Init()
	{
		device = WindowsEngine::GetInstance().GetDevice();
		d3dDevice = device->GetD3DDevice();

		finishingPostFX = std::make_unique<NoParamPostFX>("FinishingPostFX");

		pixelation		= std::make_unique<NoParamPostFX>("Pixelisation");
		distortion			= std::make_unique<NoParamPostFX>("Distortion");
		radialBlur			= std::make_unique<RadialBlur>();
		cursedRadialBlur	= std::make_unique<NoParamPostFX>("CursedRadialBlur");
		invColor			= std::make_unique<ColorEffect>();
		bloom				= std::make_unique<Bloom>();
		fxaa				= std::make_unique<FXAA>();

		UpdateSize(device->GetWidth(), device->GetHeight());
	}

	void PostFXManager::UpdateSize(int width, int height)
	{
		invColor->UpdateSize();
		bloom->UpdateSize();

		targetA.Create(d3dDevice, width, height);
		targetB.Create(d3dDevice, width, height);
	}

	void PostFXManager::BeginRenderPostFX()
	{
		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		ID3D11RenderTargetView* postFXRTV = GetCurrentRTV();

		// On efface la surface de rendu 
		immediateContext->ClearRenderTargetView(postFXRTV, CLEAR_COLOR);

		// On rinitialise le tampon de profondeur
		ID3D11DepthStencilView* depthStencilView = device->GetDepthStencilView();
		immediateContext->ClearDepthStencilView(depthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);

		immediateContext->OMSetRenderTargets(1, &postFXRTV, depthStencilView);
	}

	void PostFXManager::EndRenderPostFX()
	{
		SwitchTexture();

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
			SwitchTexture();
			bloom->Draw();
		}

		if (isPixelationEnabled)
		{
			SwitchTexture();
			pixelation->Draw();
		}

		if (isDistortionEnabled)
		{
			SwitchTexture();
			distortion->Draw();
		}

		if (isRadialBlurEnabled || radialBlur.get()->GetBlurLevel() > 0.0)
		{
			SwitchTexture();
			radialBlur->Draw();
		}

		if (isCursedRadialBlurEnabled)
		{
			SwitchTexture();
			cursedRadialBlur->Draw();
		}

		if (isInvColorEnabled)
		{
			SwitchTexture();
			invColor->Draw();
		}

		if (isFXAAEnabled)
		{
			SwitchTexture();
			fxaa->Draw();
		}
	}
} // namespace RocketRace