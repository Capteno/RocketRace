#include "stdafx.h"
#include "Effects/PostFX/PostFXManager.h"

#include "Core/WindowsEngine.h"
#include "Effects/PostFX/Bloom.h"
#include "Effects/PostFX/ColorEffect.h"
#include "Effects/PostFX/FXAA.h"
#include "Effects/PostFX/NoParamPostFX.h"
#include "Effects/PostFX/RadialBlur.h"
#include "Resources/resource.h"
#include "Utils/Constants.h"
#include "Utils/DXCreate.h"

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

		D3D11_TEXTURE2D_DESC postFXDesc;
		ZeroMemory(&postFXDesc, sizeof(postFXDesc));
		postFXDesc.Width = width;
		postFXDesc.Height = height;
		postFXDesc.MipLevels = 1;
		postFXDesc.ArraySize = 1;
		postFXDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		postFXDesc.SampleDesc.Count = 1;
		postFXDesc.SampleDesc.Quality = 0;
		postFXDesc.Usage = D3D11_USAGE_DEFAULT;
		postFXDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
		postFXDesc.CPUAccessFlags = 0;
		postFXDesc.MiscFlags = 0;

		D3D11_RENDER_TARGET_VIEW_DESC descPostFXRTV;
		ZeroMemory(&descPostFXRTV, sizeof(descPostFXRTV));
		descPostFXRTV.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		descPostFXRTV.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
		descPostFXRTV.Texture2D.MipSlice = 0;

		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
		ZeroMemory(&srvDesc, sizeof(srvDesc));
		srvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MipLevels = 1;
		srvDesc.Texture2D.MostDetailedMip = 0;

		postFXTextureA = DXCreate::Texture2D(d3dDevice, postFXDesc, nullptr, DXE_ERRORCREATIONTEXTURE);
		postFXRTVA = DXCreate::RenderTargetView(d3dDevice, postFXTextureA.Get(), &descPostFXRTV, DXE_ERRORCREATIONRENDERTARGET);
		postFXSRVA = DXCreate::ShaderResourceView(d3dDevice, postFXTextureA.Get(), &srvDesc, DXE_ERRORCREATIONSHADERRESOURCEVIEW);

		postFXTextureB = DXCreate::Texture2D(d3dDevice, postFXDesc, nullptr, DXE_ERRORCREATIONTEXTURE);
		postFXRTVB = DXCreate::RenderTargetView(d3dDevice, postFXTextureB.Get(), &descPostFXRTV, DXE_ERRORCREATIONRENDERTARGET);
		postFXSRVB = DXCreate::ShaderResourceView(d3dDevice, postFXTextureB.Get(), &srvDesc, DXE_ERRORCREATIONSHADERRESOURCEVIEW);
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

	void PostFXManager::PreparePostFX()
	{
		SwitchTexture();

		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		ID3D11RenderTargetView* postFXRTV = GetCurrentRTV();

		// On efface la surface de rendu 
		immediateContext->ClearRenderTargetView(postFXRTV, CLEAR_COLOR);

		immediateContext->OMSetRenderTargets(1, &postFXRTV, nullptr);
	}

	void PostFXManager::EndRenderPostFX()
	{
		SwitchTexture();

		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		ID3D11RenderTargetView* renderTargetView = device->GetRenderTargetView();

		// On efface la surface de rendu 
		immediateContext->ClearRenderTargetView(renderTargetView, CLEAR_COLOR);
		ID3D11DepthStencilView* depthStencilView = device->GetDepthStencilView();

		//device->EnableDepthBuffer();
		immediateContext->OMSetRenderTargets(1, &renderTargetView, depthStencilView);

		finishingPostFX->Draw();
		immediateContext->ClearDepthStencilView(depthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);
	}

	void PostFXManager::Apply()
	{
		if (isBloomEnabled)
		{
			PreparePostFX();
			bloom->Draw();
		}

		if (isPixelationEnabled)
		{
			PreparePostFX();
			pixelation->Draw();
		}

		if (isDistortionEnabled)
		{
			PreparePostFX();
			distortion->Draw();
		}

		if (isRadialBlurEnabled || radialBlur.get()->GetBlurLevel() > 0.0)
		{
			PreparePostFX();
			radialBlur->Draw();
		}

		if (isCursedRadialBlurEnabled)
		{
			PreparePostFX();
			cursedRadialBlur->Draw();
		}

		if (isInvColorEnabled)
		{
			PreparePostFX();
			invColor->Draw();
		}

		if (isFXAAEnabled)
		{
			PreparePostFX();
			fxaa->Draw();
		}
	}
} // namespace RocketRace
