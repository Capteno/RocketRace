#pragma once 
#include "Dispositif/Dispositif.h"
#include "Light/TypeLight.h"
#include "Utils/DXCreate.h"

namespace PM3D
{
	// 
	// Classe DispositifD3D11 
	// 
	// BUT : Classe permettant d'implanter un dispositif de rendu 
	// Direct3D 
	// 
	class DispositifD3D11 : public Dispositif
	{
	private:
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
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVSun;
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVMoon;
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVSpot1;
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVSpot2;
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVSpot3;
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVHeadlightG;
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVHeadlightD;
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVProjG;
		ComPtr<ID3D11DepthStencilView> pShadowMapDSVProjD;

		ComPtr<ID3D11RasterizerState> mSolidCullBackRS;
		ComPtr<ID3D11RasterizerState> mSolidCullBackRSNoClip;

		// Pour le mélange alpha (transparence)
		ComPtr<ID3D11BlendState> alphaBlendEnable;
		ComPtr<ID3D11BlendState> alphaBlendDisable;

		ComPtr<ID3D11Debug> debug;

		void InitBlendStates();
	public:
		DispositifD3D11(const CDS_MODE cdsMode, const HWND hWnd);
		~DispositifD3D11();

		DispositifD3D11(const DispositifD3D11&) = delete;
		DispositifD3D11& operator=(const DispositifD3D11&) = delete;

		ID3D11Device* GetD3DDevice() noexcept { return pD3DDevice.Get(); }
		ID3D11DeviceContext* GetImmediateContext() noexcept { return pImmediateContext.Get(); }
		IDXGISwapChain* GetSwapChain() noexcept { return pSwapChain.Get(); }
		ID3D11RenderTargetView* GetRenderTargetView() noexcept { return pRenderTargetView.Get(); }
		ID3D11DepthStencilView* GetDepthStencilView() noexcept { return pDepthStencilView.Get(); }
		ID3D11DepthStencilState* GetDepthStencilState() noexcept { return pDepthStencilState.Get(); }

		ID3D11Texture2D* GetShadowMaps() noexcept;
		ID3D11DepthStencilView* GetShadowMapDSV(STypeLight::Enum typeLight) noexcept;
		ID3D11ShaderResourceView* GetShadowMapsSRV() noexcept;

		virtual void PresentSpecific() override;

		void InitDepthBuffer();

		void UpdateSize(int width, int height);

		void CreateRenderTarget();

		void CreateDepthStencil(int width, int height);

		void CreateShadowMap(int width, int height);

		void SetViewPort(int width, int height);
		
		void ActiverMelangeAlpha();
		void DesactiverMelangeAlpha();

		void ActiverDepthBuffer();
		void DesactiverDepthBuffer();

		void ActiverClipping();
		void DesactiverClipping();
	};
}

