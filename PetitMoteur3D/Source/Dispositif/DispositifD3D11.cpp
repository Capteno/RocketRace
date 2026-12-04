#include "stdafx.h"
#include "Dispositif/DispositifD3D11.h"

#include "Dispositif/Dispositif.h"
#include "Dispositif/InfoDispositif.h"
#include "Effet/PostFX/PostFXManager.h"
#include "Light/TypeLight.h"
#include "Ressource/resource.h"
#include "Utils/Constantes.h"
#include "Utils/DXCreate.h"
#include "Utils/DXError.h"

namespace PM3D
{
	void DispositifD3D11::InitBlendStates()
	{
		D3D11_BLEND_DESC blendDesc;

		// Effacer la description
		ZeroMemory(&blendDesc, sizeof(D3D11_BLEND_DESC));
		// On initialise la description pour un mélange alpha classique
		blendDesc.RenderTarget[0].BlendEnable = TRUE;
		blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
		blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
		blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
		blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
		blendDesc.RenderTarget[0].RenderTargetWriteMask =
			D3D11_COLOR_WRITE_ENABLE_ALL;
		// On créé l’état alphaBlendEnable
		alphaBlendEnable = DXCreate::BlendState(pD3DDevice.Get(), blendDesc, DXE_ERREURCREATION_BLENDSTATE);
		// Seul le booleen BlendEnable nécessite d’être modifié
		blendDesc.RenderTarget[0].BlendEnable = FALSE;
		// On créé l’état alphaBlendDisable
		alphaBlendDisable = DXCreate::BlendState(pD3DDevice.Get(), blendDesc, DXE_ERREURCREATION_BLENDSTATE);
		
		// Activer le mélange - alpha blending.
		pImmediateContext->OMSetBlendState(alphaBlendEnable.Get(), nullptr,
			0xffffffff);
	}
	// FONCTION : DispositifD3D11, constructeur paramètré 
	// BUT : Constructeur de notre classe spécifique de dispositif 
	// PARAMÈTRES: 
	// cdsMode: CDS_FENETRE application fenêtrée 
	// CDS_PLEIN_ECRAN application plein écran 
	// 
	// hWnd: Handle sur la fenêtre Windows de l'application, 
	// nécessaire pour la fonction de création du 
	// dispositif 
	DispositifD3D11::DispositifD3D11(const CDS_MODE cdsMode, const HWND hWnd) {
		UINT createDeviceFlags = 0;

		#ifdef _DEBUG 
			createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
		#endif 

		const D3D_FEATURE_LEVEL featureLevels[] =
		{
			D3D_FEATURE_LEVEL_11_1,
			D3D_FEATURE_LEVEL_11_0,
			D3D_FEATURE_LEVEL_10_0
		};

		constexpr UINT numFeatureLevels = ARRAYSIZE(featureLevels);

		DXGI_SWAP_CHAIN_DESC sd;
		ZeroMemory(&sd, sizeof(sd));

		// Obtenir les informations de l’adaptateur de défaut (ie sur l'ecran)
		const InfoDispositif Dispo0(ADAPTATEUR_COURANT);
		widthScreen = Dispo0.GetLargeur();
		heightScreen = Dispo0.GetHauteur();

		// Obtenir les informations sur la fenêtre
		RECT rc;
		GetClientRect(hWnd, &rc);
		widthWindow = rc.right - rc.left;
		heightWindow = rc.bottom - rc.top;

		switch (cdsMode)
		{
		case CDS_FENETRE:
			sd.Windowed = TRUE;
			break;
		case CDS_PLEIN_ECRAN:
			sd.Windowed = FALSE;
			widthWindow = widthScreen;
			heightWindow = heightScreen;
			break;
		}

		sd.BufferCount = 1;
		sd.BufferDesc.Width = widthWindow;						// On peut aussi mettre 0 (il s'adaptera à la taille de la fenêtre)
		sd.BufferDesc.Height = heightWindow;					// On peut aussi mettre 0 (il s'adaptera à la taille de la fenêtre)
		sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		sd.BufferDesc.RefreshRate.Numerator = IMAGES_PAR_SECONDE;
		sd.BufferDesc.RefreshRate.Denominator = 1;
		sd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
		sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		sd.OutputWindow = hWnd;
		sd.SampleDesc.Count = 1;
		sd.SampleDesc.Quality = 0;
		//sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
		sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

		// Création dispositif, chaine d'échange et contexte 
		DXCreate::DeviceAndSwapChain d3d = DXCreate::DeviceWithSwapChain(createDeviceFlags, featureLevels, numFeatureLevels, sd, DXE_ERREURCREATIONDEVICE);
		pD3DDevice = std::move(d3d.device);
		pImmediateContext = std::move(d3d.context);
		pSwapChain = std::move(d3d.swapChain);

		CreateRenderTarget();
		
		CreateShadowMap(widthWindow, heightWindow);
		
		InitDepthBuffer();

		
		// Initialiser les états de mélange (blending states)
		InitBlendStates();

		pImmediateContext->OMSetDepthStencilState(pDepthStencilState.Get(), 1);
		pImmediateContext->OMSetRenderTargets(1, pRenderTargetView.GetAddressOf(), pDepthStencilView.Get());

		SetViewPort(widthWindow, heightWindow);

		D3D11_RASTERIZER_DESC rsDesc;
		ZeroMemory(&rsDesc, sizeof(D3D11_RASTERIZER_DESC));
		rsDesc.FillMode = D3D11_FILL_SOLID;
		rsDesc.CullMode = D3D11_CULL_BACK;
		rsDesc.FrontCounterClockwise = false;
		rsDesc.DepthClipEnable = true;
		mSolidCullBackRS = DXCreate::RasterizerState(pD3DDevice.Get(), rsDesc, 0);

		rsDesc.DepthClipEnable = false;
		mSolidCullBackRSNoClip = DXCreate::RasterizerState(pD3DDevice.Get(), rsDesc, 0);

		ActiverClipping();

		// Interface absente sans la couche de débogage (Release) : échec ignoré volontairement
		static_cast<void>(pD3DDevice.As(&debug));
	}

	DispositifD3D11::~DispositifD3D11()
	{
		if (pImmediateContext)
		{
			pImmediateContext->ClearState();
		}

		pRenderTargetView.Reset();
		pImmediateContext.Reset();
		pSwapChain.Reset();
		pD3DDevice.Reset();
		pDepthStencilView.Reset();
		pDepthTexture.Reset();
		mSolidCullBackRS.Reset();
		mSolidCullBackRSNoClip.Reset();
		pDepthStencilState.Reset();
		pDepthStencilStateDisabled.Reset();
		alphaBlendEnable.Reset();
		alphaBlendDisable.Reset();

		pShadowMapDSVSun.Reset();
		pShadowMapDSVMoon.Reset();
		pShadowMapDSVSpot1.Reset();
		pShadowMapDSVSpot2.Reset();
		pShadowMapDSVSpot3.Reset();
		pShadowMapDSVHeadlightG.Reset();
		pShadowMapDSVHeadlightD.Reset();
		pShadowMapDSVProjG.Reset();
		pShadowMapDSVProjD.Reset();
		pShadowMapsSRV.Reset();
		pShadowMaps.Reset();
		
		// Le rapport doit venir après la libération de tout le reste
		if (debug) {
			debug->ReportLiveDeviceObjects(D3D11_RLDO_DETAIL);
			debug.Reset();
		}
	}

	void DispositifD3D11::PresentSpecific() {
		pSwapChain->Present(1, 0);
	}

	void DispositifD3D11::InitDepthBuffer()
	{
		CreateDepthStencil(widthWindow, heightWindow);

		// Création de l'état de profondeur et stencil (DepthStencilState) avec LESS_EQUAL et DEPTH_WRITE_MASK_ZERO
		D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};//CD3D11_DEPTH_STENCIL_DESC(D3D11_DEFAULT);
		ZeroMemory(&depthStencilDesc, sizeof(depthStencilDesc));
		depthStencilDesc.DepthEnable = TRUE;
		depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
		depthStencilDesc.StencilEnable = FALSE;

		pDepthStencilState = DXCreate::DepthStencilState(pD3DDevice.Get(), depthStencilDesc, 0);
		D3D11_DEPTH_STENCIL_DESC depthNoWriteDesc = depthStencilDesc;
		depthNoWriteDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; // Bloquer l'écriture dans le Z-buffer
		pDepthStencilStateDisabled = DXCreate::DepthStencilState(pD3DDevice.Get(), depthNoWriteDesc, 0);
	}

	void DispositifD3D11::UpdateSize(int width, int height) {
		widthWindow = width;
		heightWindow = height;

		pRenderTargetView.Reset();
		pDepthTexture.Reset();
		pDepthStencilView.Reset();

		pImmediateContext->OMSetRenderTargets(0, nullptr, nullptr);	// le back buffer ne doit plus être lié, sinon ResizeBuffers échoue
		ThrowIfFailed(pSwapChain->ResizeBuffers(1, width, height, DXGI_FORMAT_UNKNOWN, 0));

		CreateRenderTarget();
		CreateDepthStencil(width, height);
		
		PostFXManager::GetInstance().UpdateSize(width, height);

		SetViewPort(width, height);
	}

	void DispositifD3D11::CreateRenderTarget() {

		// Création d'un « render target view » 
		const ComPtr<ID3D11Texture2D> pBackBuffer = DXCreate::BackBuffer(pSwapChain.Get(), DXE_ERREUROBTENTIONBUFFER);
		pRenderTargetView = DXCreate::RenderTargetView(pD3DDevice.Get(), pBackBuffer.Get(), nullptr, DXE_ERREURCREATIONRENDERTARGET);
	}

	void DispositifD3D11::CreateDepthStencil(int width, int height) {
		D3D11_TEXTURE2D_DESC depthTextureDesc;
		ZeroMemory(&depthTextureDesc, sizeof(depthTextureDesc));
		depthTextureDesc.Width = width;
		depthTextureDesc.Height = height;
		depthTextureDesc.MipLevels = 1;
		depthTextureDesc.ArraySize = 1;
		depthTextureDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
		depthTextureDesc.SampleDesc.Count = 1;
		depthTextureDesc.SampleDesc.Quality = 0;
		depthTextureDesc.Usage = D3D11_USAGE_DEFAULT;
		depthTextureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
		depthTextureDesc.CPUAccessFlags = 0;
		depthTextureDesc.MiscFlags = 0;
		pDepthTexture = DXCreate::Texture2D(pD3DDevice.Get(), depthTextureDesc, nullptr, DXE_ERREURCREATIONTEXTURE);

		// Création de la vue du tampon de profondeur (ou de stencil)
		D3D11_DEPTH_STENCIL_VIEW_DESC descDSView;
		ZeroMemory(&descDSView, sizeof(descDSView));
		descDSView.Format = depthTextureDesc.Format;
		descDSView.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		descDSView.Texture2D.MipSlice = 0;
		pDepthStencilView = DXCreate::DepthStencilView(pD3DDevice.Get(), pDepthTexture.Get(),
			&descDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);
	}

	void DispositifD3D11::CreateShadowMap(int /*width*/, int /*height*/)	// Shadow map à taille fixe (2048), indépendante de la fenêtre
	{

		// ================== Texture ==================
		D3D11_TEXTURE2D_DESC shadowMapDesc;
		ZeroMemory(&shadowMapDesc, sizeof(shadowMapDesc));
		shadowMapDesc.Width = 2048;
		shadowMapDesc.Height = 2048;
		shadowMapDesc.MipLevels = 1;
		shadowMapDesc.ArraySize = NB_LIGHTS;
		shadowMapDesc.Format = DXGI_FORMAT_R32_TYPELESS;
		shadowMapDesc.SampleDesc.Count = 1;
		shadowMapDesc.SampleDesc.Quality = 0;
		shadowMapDesc.Usage = D3D11_USAGE_DEFAULT;
		shadowMapDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
		shadowMapDesc.CPUAccessFlags = 0;
		shadowMapDesc.MiscFlags = 0;

		pShadowMaps = DXCreate::Texture2D(pD3DDevice.Get(), shadowMapDesc, nullptr, DXE_ERREURCREATIONTEXTURE);

		// ================== ShaderResourceView ==================
		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
		ZeroMemory(&srvDesc, sizeof(srvDesc));
		srvDesc.Format = DXGI_FORMAT_R32_FLOAT;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
		srvDesc.Texture2DArray.MostDetailedMip = 0;
		srvDesc.Texture2DArray.MipLevels = 1;
		srvDesc.Texture2DArray.FirstArraySlice = 0;
		srvDesc.Texture2DArray.ArraySize = NB_LIGHTS;

		pShadowMapsSRV = DXCreate::ShaderResourceView(pD3DDevice.Get(), pShadowMaps.Get(),
			&srvDesc, DXE_ERREURCREATIONSHADERRESOURCEVIEW);

		// ================== DepthStencilView ==================
		D3D11_DEPTH_STENCIL_VIEW_DESC descShadowMapDSView;
		ZeroMemory(&descShadowMapDSView, sizeof(descShadowMapDSView));
		descShadowMapDSView.Format = DXGI_FORMAT_D32_FLOAT;
		descShadowMapDSView.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		// ------------------ Sun ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 0; // <---- 0

		pShadowMapDSVSun = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		// ------------------ Moon ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 1; // <---- 1
		
		pShadowMapDSVMoon = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		// ------------------ Spot1 ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 2; // <---- 2

		pShadowMapDSVSpot1 = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		// ------------------ Spot2 ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 3; // <---- 3

		pShadowMapDSVSpot2 = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		// ------------------ Spot3 ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 4; // <---- 4

		pShadowMapDSVSpot3 = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		// ------------------ HeadlightG ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 5; // <---- 5

		pShadowMapDSVHeadlightG = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		// ------------------ HeadlightD ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 6; // <---- 6

		pShadowMapDSVHeadlightD = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		// ------------------ ProjG ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 7; // <---- 7

		pShadowMapDSVProjG = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		// ------------------ ProjD ------------------
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 8; // <---- 8

		pShadowMapDSVProjD = DXCreate::DepthStencilView(pD3DDevice.Get(), pShadowMaps.Get(),
			&descShadowMapDSView, DXE_ERREURCREATIONDEPTHSTENCILTARGET);
	}

	void DispositifD3D11::SetViewPort(int width, int height) {
		D3D11_VIEWPORT vp;
		vp.Width = static_cast<float>(width);
		vp.Height = static_cast<float>(height);
		vp.MinDepth = 0.0f;
		vp.MaxDepth = 1.0f;
		vp.TopLeftX = 0;
		vp.TopLeftY = 0;
		pImmediateContext->RSSetViewports(1, &vp);
	}
	void DispositifD3D11::ActiverMelangeAlpha()
	{
		// Activer le mélange - alpha blending.
		pImmediateContext->OMSetBlendState(alphaBlendEnable.Get(), nullptr,
			0xffffffff);
	}
	void DispositifD3D11::DesactiverMelangeAlpha()
	{
		// Désactiver le mélange - alpha blending.
		pImmediateContext->OMSetBlendState(alphaBlendDisable.Get(), nullptr,
			0xffffffff);
	}
	void DispositifD3D11::ActiverDepthBuffer()
	{
		pImmediateContext->OMSetDepthStencilState(pDepthStencilState.Get(), 1);
	}
	void DispositifD3D11::DesactiverDepthBuffer()
	{
		pImmediateContext->OMSetDepthStencilState(pDepthStencilStateDisabled.Get(), 1);
	}

	void DispositifD3D11::ActiverClipping()
	{
		pImmediateContext->RSSetState(mSolidCullBackRS.Get());
	}

	void DispositifD3D11::DesactiverClipping()
	{
		pImmediateContext->RSSetState(mSolidCullBackRSNoClip.Get());
	}

	ID3D11Texture2D* DispositifD3D11::GetShadowMaps() noexcept { return pShadowMaps.Get(); }
	ID3D11DepthStencilView* DispositifD3D11::GetShadowMapDSV(STypeLight::Enum typeLight) noexcept {
		switch (typeLight)
		{
		case STypeLight::SUN:
			return pShadowMapDSVSun.Get();
		case STypeLight::MOON:
			return pShadowMapDSVMoon.Get();
		case STypeLight::SPOT1:
			return pShadowMapDSVSpot1.Get();
		case STypeLight::SPOT2:
			return pShadowMapDSVSpot2.Get();
		case STypeLight::SPOT3:
			return pShadowMapDSVSpot3.Get();
		case STypeLight::HEADLIGHT_G:
			return pShadowMapDSVHeadlightG.Get();
		case STypeLight::HEADLIGHT_D:
			return pShadowMapDSVHeadlightD.Get();
		case STypeLight::PROJ_G:
			return pShadowMapDSVProjG.Get();
		case STypeLight::PROJ_D:
			return pShadowMapDSVProjD.Get();
		default:
			return nullptr;
		}
	}

	ID3D11ShaderResourceView* DispositifD3D11::GetShadowMapsSRV() noexcept { return pShadowMapsSRV.Get(); }
}