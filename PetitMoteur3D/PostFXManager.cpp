#include "stdafx.h"

#include "util.h"
#include "resource.h"
#include "MoteurWindows.h"
#include "PostFXManager.h"

void PostFXManager::Init()
{
	pDispositif = MoteurWindows::GetInstance().GetDispositif();
	pD3DDevice = pDispositif->GetD3DDevice();

	pFinishingPostFX = std::make_unique<NoParamPostFX>("FinishingPostFX");

	UpdateSize(pDispositif->GetLargeur(), pDispositif->GetHauteur());

	pPixelisation		= std::make_unique<NoParamPostFX>("Pixelisation");
	pDistortion			= std::make_unique<NoParamPostFX>("Distortion");
	pRadialBlur			= std::make_unique<NoParamPostFX>("RadialBlur");
	pCursedRadialBlur	= std::make_unique<NoParamPostFX>("CursedRadialBlur");
}

void PostFXManager::UpdateSize(int width, int height)
{
	DXRelacher(pPostFXTextureA);
	DXRelacher(pPostFXRTVA);
	DXRelacher(pPostFXSRVA);

	DXRelacher(pPostFXTextureB);
	DXRelacher(pPostFXRTVB);
	DXRelacher(pPostFXSRVB);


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

	DXEssayer(pD3DDevice->CreateTexture2D(&postFXDesc, nullptr, &pPostFXTextureA), DXE_ERREURCREATIONTEXTURE);
	DXEssayer(pD3DDevice->CreateRenderTargetView(pPostFXTextureA, &descPostFXRTV, &pPostFXRTVA), DXE_ERREURCREATIONRENDERTARGET);
	DXEssayer(pD3DDevice->CreateShaderResourceView(pPostFXTextureA, &srvDesc, &pPostFXSRVA), DXE_ERREURCREATIONSHADERRESOURCEVIEW);

	DXEssayer(pD3DDevice->CreateTexture2D(&postFXDesc, nullptr, &pPostFXTextureB), DXE_ERREURCREATIONTEXTURE);
	DXEssayer(pD3DDevice->CreateRenderTargetView(pPostFXTextureB, &descPostFXRTV, &pPostFXRTVB), DXE_ERREURCREATIONRENDERTARGET);
	DXEssayer(pD3DDevice->CreateShaderResourceView(pPostFXTextureB, &srvDesc, &pPostFXSRVB), DXE_ERREURCREATIONSHADERRESOURCEVIEW);
}

void PostFXManager::BeginRenderPostFX()
{
	ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
	ID3D11RenderTargetView* pPostFXRTV = GetCurrentRTV();
	// On efface la surface de rendu 
	float Couleur[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
	pImmediateContext->ClearRenderTargetView(pPostFXRTV, Couleur);

	// On réinitialise le tampon de profondeur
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
	float Couleur[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
	pImmediateContext->ClearRenderTargetView(pPostFXRTV, Couleur);

	pImmediateContext->OMSetRenderTargets(1, &pPostFXRTV, nullptr);
}

void PostFXManager::EndRenderPostFX()
{
	SwitchTexture();

	ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
	ID3D11RenderTargetView* pRenderTargetView = pDispositif->GetRenderTargetView();

	// On efface la surface de rendu 
	float Couleur[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
	pImmediateContext->ClearRenderTargetView(pRenderTargetView, Couleur);


	pImmediateContext->OMSetRenderTargets(1, &pRenderTargetView, nullptr);

	pFinishingPostFX->Draw();
}

void PostFXManager::Apply()
{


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

	if (bRadialBlur)
	{
		PreparePostFX();
		pRadialBlur->Draw();
	}

	if (bCursedRadialBlur)
	{
		PreparePostFX();
		pCursedRadialBlur->Draw();
	}
}

void PostFXManager::Cleanup()
{
	DXRelacher(pPostFXTextureA);
	DXRelacher(pPostFXRTVA);
	DXRelacher(pPostFXSRVA);

	DXRelacher(pPostFXTextureB);
	DXRelacher(pPostFXRTVB);
	DXRelacher(pPostFXSRVB);
}
