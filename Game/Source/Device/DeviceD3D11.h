#pragma once
#include "Light/LightId.h"
#include "Utils/DXCreate.h"

#include <array>

namespace RocketRace
{
	// Mode d'affichage : fenêtré ou plein écran
	enum class DisplayMode
	{
		Windowed,
		FullScreen
	};

	// Dispositif de rendu Direct3D 11
	class DeviceD3D11
	{
	private:
		// Taille de l'écran principal
		uint32_t widthScreen = 0;
		uint32_t heightScreen = 0;

		// Taille de la zone de rendu
		uint32_t widthWindow = 0;
		uint32_t heightWindow = 0;

		// Dispositif, contexte et chaîne d'échange
		ComPtr<ID3D11Device> d3dDevice;
		ComPtr<ID3D11DeviceContext> immediateContext;
		ComPtr<IDXGISwapChain> swapChain;
		ComPtr<ID3D11RenderTargetView> renderTargetView;

		// Tampon de profondeur
		ComPtr<ID3D11Texture2D> depthTexture;
		ComPtr<ID3D11DepthStencilView> depthStencilView;
		ComPtr<ID3D11DepthStencilState> depthStencilState;
		ComPtr<ID3D11DepthStencilState> depthStencilStateDisabled;

		// Shadow maps (une tranche par lumière)
		ComPtr<ID3D11Texture2D> shadowMaps;
		ComPtr<ID3D11ShaderResourceView> shadowMapsSRV;

		std::array<ComPtr<ID3D11DepthStencilView>, lightCount> shadowMapsDSV;

		// États de rastérisation
		ComPtr<ID3D11RasterizerState> solidCullBackRS;
		ComPtr<ID3D11RasterizerState> solidCullBackRSNoClip;

		// Mélange alpha (transparence)
		ComPtr<ID3D11BlendState> alphaBlendEnable;
		ComPtr<ID3D11BlendState> alphaBlendDisable;

		ComPtr<ID3D11SamplerState> sampleState;

		ComPtr<ID3D11Debug> debug;

		void InitBlendStates();
		void CreateSamplerState();
		void InitDepthBuffer();
		void CreateRenderTarget();
		void CreateDepthStencil(int width, int height);
		void CreateShadowMap();

	public:
		// ===== Cycle de vie =====
		DeviceD3D11(const DisplayMode displayMode, const HWND hWnd);
		~DeviceD3D11();

		DeviceD3D11(const DeviceD3D11&) = delete;
		DeviceD3D11& operator=(const DeviceD3D11&) = delete;

		// ===== Accesseurs =====
		uint32_t GetWidth()		const noexcept { return widthWindow; }
		uint32_t GetHeight()	const noexcept { return heightWindow; }

		uint32_t GetScreenWidth()	const noexcept { return widthScreen; }
		uint32_t GetScreenHeight()	const noexcept { return heightScreen; }

		ID3D11Device* GetD3DDevice()						noexcept { return d3dDevice.Get(); }
		ID3D11DeviceContext* GetImmediateContext()			noexcept { return immediateContext.Get(); }
		IDXGISwapChain* GetSwapChain()						noexcept { return swapChain.Get(); }
		ID3D11RenderTargetView* GetRenderTargetView()		noexcept { return renderTargetView.Get(); }
		ID3D11DepthStencilView* GetDepthStencilView()		noexcept { return depthStencilView.Get(); }
		ID3D11DepthStencilState* GetDepthStencilState()		noexcept { return depthStencilState.Get(); }
		ID3D11SamplerState* GetSamplerState()				noexcept { return sampleState.Get(); }

		ID3D11Texture2D* GetShadowMaps() noexcept;
		ID3D11DepthStencilView* GetShadowMapDSV(LightId lightId) noexcept;
		ID3D11ShaderResourceView* GetShadowMapsSRV() noexcept;

		// ===== Affichage =====
		void Present();
		void UpdateSize(int width, int height);
		void SetViewPort(int width, int height);

		// ===== États de rendu =====
		void EnableAlphaBlend();
		void DisableAlphaBlend();

		void EnableDepthBuffer();
		void DisableDepthBuffer();

		void EnableClipping();
		void DisableClipping();
	};
}
