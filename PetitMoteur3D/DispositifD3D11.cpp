#include "stdafx.h" 
#include "resource.h" 
#include "DispositifD3D11.h" 
#include "InfoDispositif.h"
#include "CameraManager.h"
#include "Util.h" 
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
		sd.BufferDesc.RefreshRate.Numerator = 60;
		sd.BufferDesc.RefreshRate.Denominator = 1;
		sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		sd.OutputWindow = hWnd;
		sd.SampleDesc.Count = 1;
		sd.SampleDesc.Quality = 0;

		// Création dispositif, chaine d'échange et contexte 
		DXEssayer(D3D11CreateDeviceAndSwapChain(0,
				D3D_DRIVER_TYPE_HARDWARE,
				NULL,
				createDeviceFlags,
				featureLevels, numFeatureLevels,
				D3D11_SDK_VERSION,
				&sd,
				&pSwapChain,
				&pD3DDevice,
				NULL,
				&pImmediateContext),
			DXE_ERREURCREATIONDEVICE);

		// Création d'un « render target view » 
		ID3D11Texture2D* pBackBuffer;
		DXEssayer(pSwapChain->GetBuffer(0,
				__uuidof(ID3D11Texture2D),
				(LPVOID*)&pBackBuffer),
			DXE_ERREUROBTENTIONBUFFER);

		DXEssayer(pD3DDevice->CreateRenderTargetView(
				pBackBuffer,
				NULL,
				&pRenderTargetView),
				DXE_ERREURCREATIONRENDERTARGET);
		pBackBuffer->Release();

		InitDepthBuffer();
		// Initialiser les états de mélange (blending states)
		InitBlendStates();
		pImmediateContext->OMSetDepthStencilState(pDepthStencilState, 1);
		pImmediateContext->OMSetRenderTargets(1, &pRenderTargetView, pDepthStencilView);

		D3D11_VIEWPORT vp;
		vp.Width = (FLOAT)widthWindow;
		vp.Height = (FLOAT)heightWindow;
		vp.MinDepth = 0.0f;
		vp.MaxDepth = 1.0f;
		vp.TopLeftX = 0;
		vp.TopLeftY = 0;
		pImmediateContext->RSSetViewports(1, &vp);

		D3D11_RASTERIZER_DESC rsDesc;
		ZeroMemory(&rsDesc, sizeof(D3D11_RASTERIZER_DESC));
		rsDesc.FillMode = D3D11_FILL_SOLID;
		rsDesc.CullMode = D3D11_CULL_BACK;
		rsDesc.FrontCounterClockwise = false;
		rsDesc.DepthClipEnable = true;
		pD3DDevice->CreateRasterizerState(&rsDesc, &mSolidCullBackRS);
		pImmediateContext->RSSetState(mSolidCullBackRS);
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
	}

	void DispositifD3D11::PresentSpecific() {
		pSwapChain->Present(1, 0);
	}

	void DispositifD3D11::InitDepthBuffer()
	{
		D3D11_TEXTURE2D_DESC depthTextureDesc;
		ZeroMemory(&depthTextureDesc, sizeof(depthTextureDesc));
		depthTextureDesc.Width = widthWindow;
		depthTextureDesc.Height = heightWindow;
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
			NULL, &pDepthTexture),
			0); //remplacer 0 par DXE_ERREURCREATIONTEXTURE
		// Création de la vue du tampon de profondeur (ou de stencil)
		D3D11_DEPTH_STENCIL_VIEW_DESC descDSView;
		ZeroMemory(&descDSView, sizeof(descDSView));
		descDSView.Format = depthTextureDesc.Format;
		descDSView.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		descDSView.Texture2D.MipSlice = 0;
		DXEssayer(pD3DDevice->CreateDepthStencilView(pDepthTexture,
			&descDSView,
			&pDepthStencilView),
			0); //remplacer 0 par DXE_ERREURCREATIONDEPTHSTENCILTARGET
		// Création de l'état de profondeur et stencil (DepthStencilState) avec LESS_EQUAL et DEPTH_WRITE_MASK_ZERO
		D3D11_DEPTH_STENCIL_DESC depthStencilDesc = CD3D11_DEPTH_STENCIL_DESC(D3D11_DEFAULT);
		ZeroMemory(&depthStencilDesc, sizeof(depthStencilDesc));
		depthStencilDesc.DepthEnable = TRUE;
		depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

		DXEssayer(pD3DDevice->CreateDepthStencilState(&depthStencilDesc, &pDepthStencilState), 0);
		depthStencilDesc.DepthEnable = FALSE;
		DXEssayer(pD3DDevice->CreateDepthStencilState(&depthStencilDesc, &pDepthStencilStateDisabled), 0);
	}

	void DispositifD3D11::WindowResize(int width, int height) {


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
			NULL, &pDepthTexture),
			0); //remplacer 0 par DXE_ERREURCREATIONTEXTURE
		// Création de la vue du tampon de profondeur (ou de stencil)
		D3D11_DEPTH_STENCIL_VIEW_DESC descDSView;
		ZeroMemory(&descDSView, sizeof(descDSView));
		descDSView.Format = depthTextureDesc.Format;
		descDSView.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		descDSView.Texture2D.MipSlice = 0;
		DXEssayer(pD3DDevice->CreateDepthStencilView(pDepthTexture,
			&descDSView,
			&pDepthStencilView),
			0); //remplacer 0 par DXE_ERREURCREATIONDEPTHSTENCILTARGET


		DXGI_MODE_DESC* modeDesc = new DXGI_MODE_DESC();
		modeDesc->Width = width;
		modeDesc->Height = height;
		modeDesc->RefreshRate.Numerator = 60;
		modeDesc->RefreshRate.Denominator = 1;
		modeDesc->Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		///pMonMoteur->GetDispositif()->Relacher();
		//pMonMoteur->GetDispositif()->GetSwapChain()->ResizeTarget(modeDesc);

		pImmediateContext->OMSetRenderTargets(0, 0, 0);
		pRenderTargetView->Release();

		//HRESULT hr2 = pMonMoteur->GetDispositif()->GetSwapChain()->ResizeTarget(modeDesc);

		HRESULT hr = pSwapChain->ResizeBuffers(1, 0, 0, DXGI_FORMAT_UNKNOWN, 0);


	   // Get buffer and create a render-target-view.
		ID3D11Texture2D* pBuffer;
		pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBuffer);
		GetD3DDevice()->CreateRenderTargetView(pBuffer, NULL, &pRenderTargetView);
		pBuffer->Release();

		pImmediateContext->OMSetRenderTargets(1, &pRenderTargetView, pDepthStencilView);

		// Set up the viewport.
		D3D11_VIEWPORT vp;
		vp.Width = width;
		vp.Height = height;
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
		pImmediateContext->OMSetDepthStencilState(pDepthStencilStateDisabled,1);
	}
	void DispositifD3D11::DesactiverMelangeAlpha()
	{
		// Désactiver le mélange - alpha blending.
		pImmediateContext->OMSetBlendState(alphaBlendDisable, nullptr,
			0xffffffff);
		pImmediateContext->OMSetDepthStencilState(pDepthStencilState, 1);
	}
}