#include "stdafx.h" 
#include "../resource.h" 
#include "DispositifD3D11.h" 
#include "InfoDispositif.h"
#include "../CameraManager.h"
#include "../LightManager.h"
#include "../PostFXManager.h"
#include "../Util.h" 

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
		DXEssayer(pD3DDevice->CreateBlendState(&blendDesc, &alphaBlendEnable),
			DXE_ERREURCREATION_BLENDSTATE);
		// Seul le booleen BlendEnable nécessite d’être modifié
		blendDesc.RenderTarget[0].BlendEnable = FALSE;
		// On créé l’état alphaBlendDisable
		DXEssayer(pD3DDevice->CreateBlendState(&blendDesc, &alphaBlendDisable),
			DXE_ERREURCREATION_BLENDSTATE);
		
		// Activer le mélange - alpha blending.
		pImmediateContext->OMSetBlendState(alphaBlendEnable, nullptr,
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

		D3D_FEATURE_LEVEL featureLevel;
		const D3D_FEATURE_LEVEL featureLevels[] =
		{
			D3D_FEATURE_LEVEL_11_1,
			D3D_FEATURE_LEVEL_11_0,
			D3D_FEATURE_LEVEL_10_0
		};

		const UINT numFeatureLevels = ARRAYSIZE(featureLevels);

		pImmediateContext = nullptr;
		pSwapChain = nullptr;
		pRenderTargetView = nullptr;
		mSolidCullBackRS = nullptr;
		pDepthStencilState = nullptr;
		pDepthStencilStateDisabled = nullptr;
		alphaBlendEnable = nullptr;
		alphaBlendDisable = nullptr;
		debug = nullptr;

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
		DXEssayer(D3D11CreateDeviceAndSwapChain(0,
				D3D_DRIVER_TYPE_HARDWARE,
				nullptr,
				createDeviceFlags,
				featureLevels, numFeatureLevels,
				D3D11_SDK_VERSION,
				&sd,
				&pSwapChain,
				&pD3DDevice,
				&featureLevel,
				&pImmediateContext),
			DXE_ERREURCREATIONDEVICE);

		CreateRenderTarget();
		
		CreateShadowMap(widthWindow, heightWindow);
		CreatePostFX(widthWindow, heightWindow);
		
		InitDepthBuffer();

		
		// Initialiser les états de mélange (blending states)
		InitBlendStates();

		pImmediateContext->OMSetDepthStencilState(pDepthStencilState, 1);
		pImmediateContext->OMSetRenderTargets(1, &pRenderTargetView, pDepthStencilView);

		SetViewPort(widthWindow, heightWindow);

		D3D11_RASTERIZER_DESC rsDesc;
		ZeroMemory(&rsDesc, sizeof(D3D11_RASTERIZER_DESC));
		rsDesc.FillMode = D3D11_FILL_SOLID;
		rsDesc.CullMode = D3D11_CULL_BACK;
		rsDesc.FrontCounterClockwise = false;
		rsDesc.DepthClipEnable = true;
		pD3DDevice->CreateRasterizerState(&rsDesc, &mSolidCullBackRS);

		pImmediateContext->RSSetState(mSolidCullBackRS);

		pD3DDevice->QueryInterface(__uuidof(ID3D11Debug), reinterpret_cast<void**>(&debug));
	}

	DispositifD3D11::~DispositifD3D11()
	{
		if (pImmediateContext)
		{
			pImmediateContext->ClearState();
		}

		DXRelacher(pRenderTargetView);
		DXRelacher(pImmediateContext);
		DXRelacher(pSwapChain);
		DXRelacher(pD3DDevice);
		DXRelacher(pDepthStencilView);
		DXRelacher(pDepthTexture);
		DXRelacher(mSolidCullBackRS);
		DXRelacher(pDepthStencilState);
		DXRelacher(pDepthStencilStateDisabled);
		DXRelacher(alphaBlendEnable);
		DXRelacher(alphaBlendDisable);

		DXRelacher(pShadowMapDSVSun);
		DXRelacher(pShadowMapDSVMoon);
		DXRelacher(pShadowMapDSVSpot1);
		DXRelacher(pShadowMapDSVSpot2);
		DXRelacher(pShadowMapDSVSpot3);
		DXRelacher(pShadowMapDSVHeadlightG);
		DXRelacher(pShadowMapDSVHeadlightD);
		DXRelacher(pShadowMapsSRV);
		DXRelacher(pShadowMaps);

		DXRelacher(pPostFXRTV);
		DXRelacher(pPostFXSRV);
		DXRelacher(pPostFXTexture);
		
		if (debug) {
			HRESULT gr = debug->ReportLiveDeviceObjects(D3D11_RLDO_DETAIL);
			DXRelacher(debug);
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

		DXEssayer(pD3DDevice->CreateDepthStencilState(&depthStencilDesc, &pDepthStencilState), 0);
		D3D11_DEPTH_STENCIL_DESC depthNoWriteDesc = depthStencilDesc;
		depthNoWriteDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; // Bloquer l'écriture dans le Z-buffer
		DXEssayer(pD3DDevice->CreateDepthStencilState(&depthNoWriteDesc, &pDepthStencilStateDisabled), 0);
	}

	void DispositifD3D11::UpdateSize(int width, int height) {
		widthWindow = width;
		heightWindow = height;

		DXRelacher(pRenderTargetView);
		DXRelacher(pDepthTexture);
		DXRelacher(pDepthStencilView);

		pSwapChain->ResizeBuffers(1, width, height, DXGI_FORMAT_UNKNOWN, 0);

		CreateRenderTarget();
		CreateDepthStencil(width, height);
		CreatePostFX(width, height);
		CreateShadowMap(width, height);
		PostFXManager::GetInstance().UpdateSize(width, height);

		SetViewPort(width, height);
	}

	void DispositifD3D11::CreateRenderTarget() {

		// Création d'un « render target view » 
		ID3D11Texture2D* pBackBuffer;
		DXEssayer(pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer)), DXE_ERREUROBTENTIONBUFFER);
		DXEssayer(pD3DDevice->CreateRenderTargetView(pBackBuffer, nullptr, &pRenderTargetView), DXE_ERREURCREATIONRENDERTARGET);
		DXRelacher(pBackBuffer);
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
		DXEssayer(pD3DDevice->CreateTexture2D(&depthTextureDesc,
			nullptr, &pDepthTexture),
			DXE_ERREURCREATIONTEXTURE);

		// Création de la vue du tampon de profondeur (ou de stencil)
		D3D11_DEPTH_STENCIL_VIEW_DESC descDSView;
		ZeroMemory(&descDSView, sizeof(descDSView));
		descDSView.Format = depthTextureDesc.Format;
		descDSView.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		descDSView.Texture2D.MipSlice = 0;
		DXEssayer(pD3DDevice->CreateDepthStencilView(pDepthTexture,
			&descDSView,
			&pDepthStencilView),
			DXE_ERREURCREATIONDEPTHSTENCILTARGET);
	}

	void DispositifD3D11::CreateShadowMap(int width, int height)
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

		DXEssayer(pD3DDevice->CreateTexture2D(&shadowMapDesc,
			nullptr, &pShadowMaps),
			DXE_ERREURCREATIONTEXTURE);

		// ================== ShaderResourceView ==================
		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
		ZeroMemory(&srvDesc, sizeof(srvDesc));
		srvDesc.Format = DXGI_FORMAT_R32_FLOAT;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
		srvDesc.Texture2DArray.MostDetailedMip = 0;
		srvDesc.Texture2DArray.MipLevels = 1;
		srvDesc.Texture2DArray.FirstArraySlice = 0;
		srvDesc.Texture2DArray.ArraySize = NB_LIGHTS;

		DXEssayer(pD3DDevice->CreateShaderResourceView(pShadowMaps,
			&srvDesc,
			&pShadowMapsSRV),
			DXE_ERREURCREATIONSHADERRESOURCEVIEW);

		// ================== DepthStencilView ==================
		D3D11_DEPTH_STENCIL_VIEW_DESC descShadowMapDSView;
		ZeroMemory(&descShadowMapDSView, sizeof(descShadowMapDSView));
		descShadowMapDSView.Format = DXGI_FORMAT_D32_FLOAT;
		descShadowMapDSView.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 0; // <---- 0
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		// ------------------ Sun ------------------
		DXEssayer(pD3DDevice->CreateDepthStencilView(pShadowMaps,
			&descShadowMapDSView,
			&pShadowMapDSVSun),
			DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 1; // <---- 1
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		// ------------------ Moon ------------------
		DXEssayer(pD3DDevice->CreateDepthStencilView(pShadowMaps,
			&descShadowMapDSView,
			&pShadowMapDSVMoon),
			DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 2; // <---- 2
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		// ------------------ Spot1 ------------------
		DXEssayer(pD3DDevice->CreateDepthStencilView(pShadowMaps,
			&descShadowMapDSView,
			&pShadowMapDSVSpot1),
			DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 3; // <---- 3
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		// ------------------ Spot2 ------------------
		DXEssayer(pD3DDevice->CreateDepthStencilView(pShadowMaps,
			&descShadowMapDSView,
			&pShadowMapDSVSpot2),
			DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 4; // <---- 4
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		// ------------------ Spot3 ------------------
		DXEssayer(pD3DDevice->CreateDepthStencilView(pShadowMaps,
			&descShadowMapDSView,
			&pShadowMapDSVSpot3),
			DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 5; // <---- 5
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		// ------------------ HeadlightG ------------------
		DXEssayer(pD3DDevice->CreateDepthStencilView(pShadowMaps,
			&descShadowMapDSView,
			&pShadowMapDSVHeadlightG),
			DXE_ERREURCREATIONDEPTHSTENCILTARGET);

		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.FirstArraySlice = 6; // <---- 6
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		// ------------------ HeadlightD ------------------
		DXEssayer(pD3DDevice->CreateDepthStencilView(pShadowMaps,
			&descShadowMapDSView,
			&pShadowMapDSVHeadlightD),
			DXE_ERREURCREATIONDEPTHSTENCILTARGET);
	}

	void DispositifD3D11::CreatePostFX(int width, int height)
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

		DXEssayer(pD3DDevice->CreateTexture2D(&postFXDesc,
			nullptr, &pPostFXTexture),
			DXE_ERREURCREATIONTEXTURE);

		DXEssayer(pD3DDevice->CreateRenderTargetView(pPostFXTexture,
			&descPostFXRTV,
			&pPostFXRTV),
			DXE_ERREURCREATIONRENDERTARGET);

		DXEssayer(pD3DDevice->CreateShaderResourceView(pPostFXTexture,
			&srvDesc,
			&pPostFXSRV),
			DXE_ERREURCREATIONSHADERRESOURCEVIEW);
	}

	void DispositifD3D11::SetViewPort(int width, int height) {
		D3D11_VIEWPORT vp;
		vp.Width = (FLOAT)width;
		vp.Height = (FLOAT)height;
		vp.MinDepth = 0.0f;
		vp.MaxDepth = 1.0f;
		vp.TopLeftX = 0;
		vp.TopLeftY = 0;
		pImmediateContext->RSSetViewports(1, &vp);
	}
	void DispositifD3D11::ActiverMelangeAlpha()
	{
		// Activer le mélange - alpha blending.
		pImmediateContext->OMSetBlendState(alphaBlendEnable, nullptr,
			0xffffffff);
	}
	void DispositifD3D11::DesactiverMelangeAlpha()
	{
		// Désactiver le mélange - alpha blending.
		pImmediateContext->OMSetBlendState(alphaBlendDisable, nullptr,
			0xffffffff);
	}
	void DispositifD3D11::ActiverDepthBuffer()
	{
		pImmediateContext->OMSetDepthStencilState(pDepthStencilState, 1);
	}
	void DispositifD3D11::DesactiverDepthBuffer()
	{
		pImmediateContext->OMSetDepthStencilState(pDepthStencilStateDisabled, 1);
	}

	ID3D11Texture2D* DispositifD3D11::GetShadowMaps() { return pShadowMaps; }
	ID3D11DepthStencilView* DispositifD3D11::GetShadowMapDSV(STypeLight::Enum typeLight) { 
		switch (typeLight)
		{
		case STypeLight::SUN:
			return pShadowMapDSVSun;
		case STypeLight::MOON:
			return pShadowMapDSVMoon;
		case STypeLight::SPOT1:
			return pShadowMapDSVSpot1;
		case STypeLight::SPOT2:
			return pShadowMapDSVSpot2;
		case STypeLight::SPOT3:
			return pShadowMapDSVSpot3;
		case STypeLight::HEADLIGHT_G:
			return pShadowMapDSVHeadlightG;
		case STypeLight::HEADLIGHT_D:
			return pShadowMapDSVHeadlightD;
		default:
			return nullptr;
		}
	}

	ID3D11ShaderResourceView* DispositifD3D11::GetShadowMapsSRV() { return pShadowMapsSRV; }
}