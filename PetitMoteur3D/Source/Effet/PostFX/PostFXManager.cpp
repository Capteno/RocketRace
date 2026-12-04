#include "stdafx.h"
#include "Effet/PostFX/PostFXManager.h"

#include "Core/MoteurWindows.h"
#include "Effet/PostFX/Bloom.h"
#include "Effet/PostFX/ColorEffect.h"
#include "Effet/PostFX/FXAA.h"
#include "Effet/PostFX/NoParamPostFX.h"
#include "Effet/PostFX/RadialBlur.h"
#include "Ressource/resource.h"
#include "Utils/Constantes.h"
#include "Utils/DXCreate.h"

#include <memory>

namespace PM3D
{
	void PostFXManager::Init()
	{
		pDispositif = MoteurWindows::GetInstance().GetDispositif();
		pD3DDevice = pDispositif->GetD3DDevice();

		pFinishingPostFX = std::make_unique<NoParamPostFX>("FinishingPostFX");

		UpdateSize(pDispositif->GetLargeur(), pDispositif->GetHauteur());

		pPixelisation		= std::make_unique<NoParamPostFX>("Pixelisation");
		pDistortion			= std::make_unique<NoParamPostFX>("Distortion");
		pRadialBlur			= std::make_unique<RadialBlur>();
		pCursedRadialBlur	= std::make_unique<NoParamPostFX>("CursedRadialBlur");
		pInvColor			= std::make_unique<ColorEffect>();
		pBloom				= std::make_unique<Bloom>();
		pFXAA				= std::make_unique<FXAA>();
	}

	void PostFXManager::UpdateSize(int width, int height)
	{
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

		pPostFXTextureA = DXCreate::Texture2D(pD3DDevice, postFXDesc, nullptr, DXE_ERREURCREATIONTEXTURE);
		pPostFXRTVA = DXCreate::RenderTargetView(pD3DDevice, pPostFXTextureA.Get(), &descPostFXRTV, DXE_ERREURCREATIONRENDERTARGET);
		pPostFXSRVA = DXCreate::ShaderResourceView(pD3DDevice, pPostFXTextureA.Get(), &srvDesc, DXE_ERREURCREATIONSHADERRESOURCEVIEW);

		pPostFXTextureB = DXCreate::Texture2D(pD3DDevice, postFXDesc, nullptr, DXE_ERREURCREATIONTEXTURE);
		pPostFXRTVB = DXCreate::RenderTargetView(pD3DDevice, pPostFXTextureB.Get(), &descPostFXRTV, DXE_ERREURCREATIONRENDERTARGET);
		pPostFXSRVB = DXCreate::ShaderResourceView(pD3DDevice, pPostFXTextureB.Get(), &srvDesc, DXE_ERREURCREATIONSHADERRESOURCEVIEW);
	}

	void PostFXManager::BeginRenderPostFX()
	{
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		ID3D11RenderTargetView* pPostFXRTV = GetCurrentRTV();

		// On efface la surface de rendu 
		pImmediateContext->ClearRenderTargetView(pPostFXRTV, COULEUR);

		// On rinitialise le tampon de profondeur
		ID3D11DepthStencilView* pDepthStencilView = pDispositif->GetDepthStencilView();
		pImmediateContext->ClearDepthStencilView(pDepthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);

		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV, pDepthStencilView);
	}

	void PostFXManager::PreparePostFX()
	{
		SwitchTexture();

		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		ID3D11RenderTargetView* pPostFXRTV = GetCurrentRTV();

		// On efface la surface de rendu 
		pImmediateContext->ClearRenderTargetView(pPostFXRTV, COULEUR);

		pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV, nullptr);
	}

	void PostFXManager::EndRenderPostFX()
	{
		SwitchTexture();

		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		ID3D11RenderTargetView* pRenderTargetView = pDispositif->GetRenderTargetView();

		// On efface la surface de rendu 
		pImmediateContext->ClearRenderTargetView(pRenderTargetView, COULEUR);
		ID3D11DepthStencilView* pDepthStencilView = pDispositif->GetDepthStencilView();

		//pDispositif->ActiverDepthBuffer();
		pImmediateContext->OMSetRenderTargets(1, &pRenderTargetView, pDepthStencilView);

		pFinishingPostFX->Draw();
		pImmediateContext->ClearDepthStencilView(pDepthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);
	}

	void PostFXManager::Apply()
	{
		if (bBloom)
		{
			PreparePostFX();
			pBloom->Draw();
		}

		if (bPixelisation)
		{
			PreparePostFX();
			pPixelisation->Draw();
		}

		if (bDistortion)
		{
			PreparePostFX();
			pDistortion->Draw();
		}

		if (bRadialBlur || pRadialBlur.get()->GetBlurLevel() > 0.0)
		{
			PreparePostFX();
			pRadialBlur->Draw();
		}

		if (bCursedRadialBlur)
		{
			PreparePostFX();
			pCursedRadialBlur->Draw();
		}

		if (bInvColor)
		{
			PreparePostFX();
			pInvColor->Draw();
		}

		if (bFXAA)
		{
			PreparePostFX();
			pFXAA->Draw();
		}
	}

	void PostFXManager::Cleanup() noexcept
	{
		pPostFXTextureA.Reset();
		pPostFXRTVA.Reset();
		pPostFXSRVA.Reset();

		pPostFXTextureB.Reset();
		pPostFXRTVB.Reset();
		pPostFXSRVB.Reset();
	}
} // namespace PM3D
