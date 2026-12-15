#include "stdafx.h"
#include "Device/DeviceD3D11.h"

#include "Light/LightId.h"
#include "Utils/Constants.h"
#include "Utils/DXCreate.h"
#include "Utils/DXError.h"

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	// displayMode : application fenêtrée ou plein écran
	// hWnd : fenêtre de l'application, nécessaire à la création de la chaîne d'échange
	DeviceD3D11::DeviceD3D11(const DisplayMode displayMode, const HWND hWnd) {
		// ===== Description de la chaîne d'échange =====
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

		// Taille de l'écran principal : sortie 0 (le moniteur) de l'adaptateur 0
		ComPtr<IDXGIAdapter> adapter;
		ComPtr<IDXGIOutput> output;
		if (SUCCEEDED(DXCreate::DXGIFactory()->EnumAdapters(0, adapter.GetAddressOf())) && SUCCEEDED(adapter->EnumOutputs(0, output.GetAddressOf())))
		{
			DXGI_OUTPUT_DESC outputDesc;
			output->GetDesc(&outputDesc);
			widthScreen = static_cast<uint32_t>(outputDesc.DesktopCoordinates.right - outputDesc.DesktopCoordinates.left);
			heightScreen = static_cast<uint32_t>(outputDesc.DesktopCoordinates.bottom - outputDesc.DesktopCoordinates.top);
		}

		// Taille de la zone cliente de la fenêtre
		RECT rc;
		GetClientRect(hWnd, &rc);
		widthWindow = rc.right - rc.left;
		heightWindow = rc.bottom - rc.top;

		switch (displayMode)
		{
		case DisplayMode::Windowed:
			sd.Windowed = TRUE;
			break;

		case DisplayMode::FullScreen:
			sd.Windowed = FALSE;
			widthWindow = widthScreen;
			heightWindow = heightScreen;
			break;
		}

		sd.BufferCount = 1;
		sd.BufferDesc.Width = widthWindow;
		sd.BufferDesc.Height = heightWindow;
		sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		sd.BufferDesc.RefreshRate.Numerator = FRAMES_PER_SECOND;
		sd.BufferDesc.RefreshRate.Denominator = 1;
		sd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
		sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		sd.OutputWindow = hWnd;
		sd.SampleDesc.Count = 1;
		sd.SampleDesc.Quality = 0;
		sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

		// ===== Dispositif, contexte et chaîne d'échange =====
		DXCreate::DeviceAndSwapChain d3d = DXCreate::DeviceWithSwapChain(createDeviceFlags, featureLevels, numFeatureLevels, sd);
		d3dDevice = std::move(d3d.device);
		immediateContext = std::move(d3d.context);
		swapChain = std::move(d3d.swapChain);

		// ===== Ressources et états =====
		CreateRenderTarget();
		CreateShadowMap();
		CreateDepthStencil(widthWindow, heightWindow);
		CreateSamplerState();

		InitDepthBuffer();
		InitBlendStates();

		EnableAlphaBlend();
		EnableDepthBuffer();
		immediateContext->OMSetRenderTargets(1, renderTargetView.GetAddressOf(), depthStencilView.Get());

		SetViewPort(widthWindow, heightWindow);

		// ===== Rastérisation =====
		D3D11_RASTERIZER_DESC rsDesc;
		ZeroMemory(&rsDesc, sizeof(D3D11_RASTERIZER_DESC));
		rsDesc.FillMode = D3D11_FILL_SOLID;
		rsDesc.CullMode = D3D11_CULL_BACK;
		rsDesc.FrontCounterClockwise = false;
		rsDesc.DepthClipEnable = true;
		solidCullBackRS = DXCreate::RasterizerState(d3dDevice.Get(), rsDesc);

		rsDesc.DepthClipEnable = false;
		solidCullBackRSNoClip = DXCreate::RasterizerState(d3dDevice.Get(), rsDesc);

		EnableClipping();

		// Interface absente sans la couche de débogage (Release) : échec ignoré volontairement
		static_cast<void>(d3dDevice.As(&debug));
	}

	DeviceD3D11::~DeviceD3D11()
	{
		if (immediateContext)
		{
			immediateContext->ClearState();
			immediateContext->Flush();	// Détruit tout de suite les objets déjà relâchés (sinon listés dans le rapport)
		}

		renderTargetView.Reset();
		immediateContext.Reset();
		swapChain.Reset();
		d3dDevice.Reset();
		depthStencilView.Reset();
		depthTexture.Reset();
		solidCullBackRS.Reset();
		sampleState.Reset();
		solidCullBackRSNoClip.Reset();
		depthStencilState.Reset();
		depthStencilStateDisabled.Reset();
		alphaBlendEnable.Reset();
		alphaBlendDisable.Reset();

		for (size_t i = 0; i < lightCount; ++i)
		{
			shadowMapsDSV[i].Reset();
		}
		shadowMapsSRV.Reset();
		shadowMaps.Reset();

		// Le rapport doit venir après la libération de tout le reste
		if (debug) {
			debug->ReportLiveDeviceObjects(D3D11_RLDO_DETAIL);
			debug.Reset();
		}
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CRÉATION ===================================================================== //
	// ==================================================================================================================================================== //

	void DeviceD3D11::InitBlendStates()
	{
		// Mélange alpha classique
		D3D11_BLEND_DESC blendDesc;
		ZeroMemory(&blendDesc, sizeof(D3D11_BLEND_DESC));
		blendDesc.RenderTarget[0].BlendEnable = TRUE;
		blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
		blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
		blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
		blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
		blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
		alphaBlendEnable = DXCreate::BlendState(d3dDevice.Get(), blendDesc);

		// Seul BlendEnable diffère pour l'état désactivé
		blendDesc.RenderTarget[0].BlendEnable = FALSE;
		alphaBlendDisable = DXCreate::BlendState(d3dDevice.Get(), blendDesc);
	}

	void DeviceD3D11::CreateSamplerState()
	{
		D3D11_SAMPLER_DESC samplerDesc;
		samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
		samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
		samplerDesc.MipLODBias = 0.0f;
		samplerDesc.MaxAnisotropy = 4;
		samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
		samplerDesc.BorderColor[0] = 0;
		samplerDesc.BorderColor[1] = 0;
		samplerDesc.BorderColor[2] = 0;
		samplerDesc.BorderColor[3] = 0;
		samplerDesc.MinLOD = 0;
		samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
		sampleState = DXCreate::SamplerState(GetD3DDevice(), samplerDesc);
	}

	void DeviceD3D11::InitDepthBuffer()
	{
		D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
		ZeroMemory(&depthStencilDesc, sizeof(depthStencilDesc));
		depthStencilDesc.DepthEnable = TRUE;
		depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
		depthStencilDesc.StencilEnable = FALSE;
		depthStencilState = DXCreate::DepthStencilState(d3dDevice.Get(), depthStencilDesc);

		D3D11_DEPTH_STENCIL_DESC depthNoWriteDesc = depthStencilDesc;
		depthNoWriteDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO; // Bloquer l'écriture dans le Z-buffer
		depthStencilStateDisabled = DXCreate::DepthStencilState(d3dDevice.Get(), depthNoWriteDesc);
	}

	void DeviceD3D11::CreateRenderTarget() {
		const ComPtr<ID3D11Texture2D> backBuffer = DXCreate::BackBuffer(swapChain.Get());
		renderTargetView = DXCreate::RenderTargetView(d3dDevice.Get(), backBuffer.Get(), nullptr);
	}

	void DeviceD3D11::CreateDepthStencil(int width, int height) {
		// ===== Texture =====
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
		depthTexture = DXCreate::Texture2D(d3dDevice.Get(), depthTextureDesc, nullptr);

		// ===== DepthStencilView =====
		D3D11_DEPTH_STENCIL_VIEW_DESC descDSView;
		ZeroMemory(&descDSView, sizeof(descDSView));
		descDSView.Format = depthTextureDesc.Format;
		descDSView.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
		descDSView.Texture2D.MipSlice = 0;
		depthStencilView = DXCreate::DepthStencilView(d3dDevice.Get(), depthTexture.Get(), &descDSView);
	}

	// Shadow map à taille fixe (SHADOW_MAP_SIZE), indépendante de la fenêtre
	void DeviceD3D11::CreateShadowMap()
	{
		// ===== Texture =====
		D3D11_TEXTURE2D_DESC shadowMapDesc;
		ZeroMemory(&shadowMapDesc, sizeof(shadowMapDesc));
		shadowMapDesc.Width = SHADOW_MAP_SIZE;
		shadowMapDesc.Height = SHADOW_MAP_SIZE;
		shadowMapDesc.MipLevels = 1;
		shadowMapDesc.ArraySize = lightCount;
		shadowMapDesc.Format = DXGI_FORMAT_R32_TYPELESS;
		shadowMapDesc.SampleDesc.Count = 1;
		shadowMapDesc.SampleDesc.Quality = 0;
		shadowMapDesc.Usage = D3D11_USAGE_DEFAULT;
		shadowMapDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
		shadowMapDesc.CPUAccessFlags = 0;
		shadowMapDesc.MiscFlags = 0;
		shadowMaps = DXCreate::Texture2D(d3dDevice.Get(), shadowMapDesc, nullptr);

		// ===== ShaderResourceView =====
		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
		ZeroMemory(&srvDesc, sizeof(srvDesc));
		srvDesc.Format = DXGI_FORMAT_R32_FLOAT;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
		srvDesc.Texture2DArray.MostDetailedMip = 0;
		srvDesc.Texture2DArray.MipLevels = 1;
		srvDesc.Texture2DArray.FirstArraySlice = 0;
		srvDesc.Texture2DArray.ArraySize = lightCount;
		shadowMapsSRV = DXCreate::ShaderResourceView(d3dDevice.Get(), shadowMaps.Get(), &srvDesc);

		// ===== DepthStencilView (une par lumière) =====
		D3D11_DEPTH_STENCIL_VIEW_DESC descShadowMapDSView;
		ZeroMemory(&descShadowMapDSView, sizeof(descShadowMapDSView));
		descShadowMapDSView.Format = DXGI_FORMAT_D32_FLOAT;
		descShadowMapDSView.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
		descShadowMapDSView.Texture2DArray.MipSlice = 0;
		descShadowMapDSView.Texture2DArray.ArraySize = 1;

		for (size_t i = 0; i < lightCount; ++i)
		{
			descShadowMapDSView.Texture2DArray.FirstArraySlice = static_cast<UINT>(i);
			shadowMapsDSV[i] = DXCreate::DepthStencilView(d3dDevice.Get(), shadowMaps.Get(), &descShadowMapDSView);
		}
	}

	// ==================================================================================================================================================== //
	// ==================================================================== ACCESSEURS ==================================================================== //
	// ==================================================================================================================================================== //

	ID3D11Texture2D* DeviceD3D11::GetShadowMaps() noexcept { return shadowMaps.Get(); }

	ID3D11DepthStencilView* DeviceD3D11::GetShadowMapDSV(LightId lightId) noexcept {
		return shadowMapsDSV[ToIndex(lightId)].Get();
	}

	ID3D11ShaderResourceView* DeviceD3D11::GetShadowMapsSRV() noexcept { return shadowMapsSRV.Get(); }

	// ==================================================================================================================================================== //
	// ==================================================================== AFFICHAGE ===================================================================== //
	// ==================================================================================================================================================== //

	void DeviceD3D11::Present() {
		swapChain->Present(1, 0);
	}

	void DeviceD3D11::UpdateSize(int width, int height) {
		widthWindow = width;
		heightWindow = height;

		renderTargetView.Reset();
		depthTexture.Reset();
		depthStencilView.Reset();

		immediateContext->OMSetRenderTargets(0, nullptr, nullptr);	// Le back buffer ne doit plus être lié, sinon ResizeBuffers échoue
		immediateContext->Flush();
		ThrowIfFailed(swapChain->ResizeBuffers(1, width, height, DXGI_FORMAT_UNKNOWN, 0));

		CreateRenderTarget();
		CreateDepthStencil(width, height);

		SetViewPort(width, height);
	}

	void DeviceD3D11::SetViewPort(int width, int height) {
		D3D11_VIEWPORT vp;
		vp.Width = static_cast<float>(width);
		vp.Height = static_cast<float>(height);
		vp.MinDepth = 0.0f;
		vp.MaxDepth = 1.0f;
		vp.TopLeftX = 0;
		vp.TopLeftY = 0;
		immediateContext->RSSetViewports(1, &vp);
	}

	// ==================================================================================================================================================== //
	// ================================================================== ÉTATS DE RENDU ================================================================== //
	// ==================================================================================================================================================== //

	void DeviceD3D11::EnableAlphaBlend()
	{
		immediateContext->OMSetBlendState(alphaBlendEnable.Get(), nullptr, 0xffffffff);
	}

	void DeviceD3D11::DisableAlphaBlend()
	{
		immediateContext->OMSetBlendState(alphaBlendDisable.Get(), nullptr, 0xffffffff);
	}

	void DeviceD3D11::EnableDepthBuffer()
	{
		immediateContext->OMSetDepthStencilState(depthStencilState.Get(), 1);
	}

	void DeviceD3D11::DisableDepthBuffer()
	{
		immediateContext->OMSetDepthStencilState(depthStencilStateDisabled.Get(), 1);
	}

	void DeviceD3D11::EnableClipping()
	{
		immediateContext->RSSetState(solidCullBackRS.Get());
	}

	void DeviceD3D11::DisableClipping()
	{
		immediateContext->RSSetState(solidCullBackRSNoClip.Get());
	}
}
