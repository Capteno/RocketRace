#pragma once 
#include "Light/LightId.h"
#include "Utils/DXCreate.h"

#include <array>

namespace RocketRace
{
	// Constantes pour mode fenêtré ou plein écran 
	enum CDS_MODE
	{
		CDS_WINDOWED,
		CDS_FULL_SCREEN
	};

	// 
	// Classe DeviceD3D11 
	// 
	// BUT : Classe permettant d'implanter un dispositif de rendu 
	// Direct3D 
	// 
	class DeviceD3D11
	{
	private:
		uint32_t widthScreen = 0;
		uint32_t heightScreen = 0;

		uint32_t widthWindow = 0;
		uint32_t heightWindow = 0;

		ComPtr<ID3D11Device> pD3DDevice;
		ComPtr<ID3D11DeviceContext> pImmediateContext;
		ComPtr<IDXGISwapChain> pSwapChain;
		ComPtr<ID3D11RenderTargetView> pRenderTargetView;

		ComPtr<ID3D11Texture2D> pDepthTexture;
		ComPtr<ID3D11DepthStencilView> pDepthStencilView;
		ComPtr<ID3D11DepthStencilState> pDepthStencilState;
		ComPtr<ID3D11DepthStencilState> pDepthStencilStateDisabled;

		ComPtr<ID3D11Texture2D> pShadowMaps;
		ComPtr<ID3D11ShaderResourceView> pShadowMapsSRV;

		std::array<ComPtr<ID3D11DepthStencilView>, lightCount> shadowMapsDSV;

		ComPtr<ID3D11RasterizerState> mSolidCullBackRS;
		ComPtr<ID3D11RasterizerState> mSolidCullBackRSNoClip;

		// Pour le mélange alpha (transparence)
		ComPtr<ID3D11BlendState> alphaBlendEnable;
		ComPtr<ID3D11BlendState> alphaBlendDisable;

		ComPtr<ID3D11SamplerState> pSampleState;

		ComPtr<ID3D11Debug> debug;

		void InitBlendStates();
		void CreateSamplerState();
	public:
		DeviceD3D11(const CDS_MODE cdsMode, const HWND hWnd);
		~DeviceD3D11();

		DeviceD3D11(const DeviceD3D11&) = delete;
		DeviceD3D11& operator=(const DeviceD3D11&) = delete;

		uint32_t GetWidth()		const noexcept { return widthWindow; }
		uint32_t GetHeight()	const noexcept { return heightWindow; }

		uint32_t GetScreenWidth()	const noexcept { return widthScreen; }
		uint32_t GetScreenHeight()	const noexcept { return heightScreen; }

		ID3D11Device* GetD3DDevice()						noexcept { return pD3DDevice.Get(); }
		ID3D11DeviceContext* GetImmediateContext()			noexcept { return pImmediateContext.Get(); }
		IDXGISwapChain* GetSwapChain()						noexcept { return pSwapChain.Get(); }
		ID3D11RenderTargetView* GetRenderTargetView()		noexcept { return pRenderTargetView.Get(); }
		ID3D11DepthStencilView* GetDepthStencilView()		noexcept { return pDepthStencilView.Get(); }
		ID3D11DepthStencilState* GetDepthStencilState()		noexcept { return pDepthStencilState.Get(); }
		ID3D11SamplerState* GetSamplerState()				noexcept { return pSampleState.Get(); }

		ID3D11Texture2D* GetShadowMaps() noexcept;
		ID3D11DepthStencilView* GetShadowMapDSV(LightId lightId) noexcept;
		ID3D11ShaderResourceView* GetShadowMapsSRV() noexcept;

		void Present();

		void InitDepthBuffer();

		void UpdateSize(int width, int height);

		void CreateRenderTarget();

		void CreateDepthStencil(int width, int height);

		void CreateShadowMap();

		void SetViewPort(int width, int height);
		
		void EnableAlphaBlend();
		void DisableAlphaBlend();

		void EnableDepthBuffer();
		void DisableDepthBuffer();

		void EnableClipping();
		void DisableClipping();
	};
}

