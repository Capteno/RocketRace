#pragma once 
#include "Dispositif.h" 
#include "../util.h"
#include "../TypeLight.h"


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
		ID3D11Device* pD3DDevice;
		ID3D11DeviceContext* pImmediateContext;
		IDXGISwapChain* pSwapChain;
		ID3D11RenderTargetView* pRenderTargetView;

		ID3D11Texture2D* pDepthTexture;
		ID3D11DepthStencilView* pDepthStencilView;
		ID3D11DepthStencilState* pDepthStencilState;
		ID3D11DepthStencilState* pDepthStencilStateDisabled;

		ID3D11Texture2D* pShadowMaps;
		ID3D11ShaderResourceView* pShadowMapsSRV;
		ID3D11DepthStencilView* pShadowMapDSVSun;
		ID3D11DepthStencilView* pShadowMapDSVMoon;
		ID3D11DepthStencilView* pShadowMapDSVSpot1;
		ID3D11DepthStencilView* pShadowMapDSVSpot2;
		ID3D11DepthStencilView* pShadowMapDSVSpot3;
		ID3D11DepthStencilView* pShadowMapDSVHeadlightG;
		ID3D11DepthStencilView* pShadowMapDSVHeadlightD;

		ID3D11Texture2D* pPostFXTexture;
		ID3D11ShaderResourceView* pPostFXSRV;
		ID3D11RenderTargetView* pPostFXRTV;

		ID3D11RasterizerState* mSolidCullBackRS;

		// Pour le mélange alpha (transparence)
		ID3D11BlendState* alphaBlendEnable;
		ID3D11BlendState* alphaBlendDisable;

		ID3D11Debug* debug;

		void InitBlendStates();
	public:
		DispositifD3D11(const CDS_MODE cdsMode, const HWND hWnd);
		~DispositifD3D11();

		ID3D11Device* GetD3DDevice() { return pD3DDevice; }
		ID3D11DeviceContext* GetImmediateContext() { return pImmediateContext; }
		IDXGISwapChain* GetSwapChain() { return pSwapChain; }
		ID3D11RenderTargetView* GetRenderTargetView() { return pRenderTargetView; }
		ID3D11DepthStencilView* GetDepthStencilView() { return pDepthStencilView; }
		ID3D11DepthStencilState* GetDepthStencilState() { return pDepthStencilState; }

		ID3D11Texture2D* GetShadowMaps();
		ID3D11DepthStencilView* GetShadowMapDSV(STypeLight::Enum typeLight);
		ID3D11ShaderResourceView* GetShadowMapsSRV();

		ID3D11Texture2D* GetPostFXTexture() { return pPostFXTexture; }
		ID3D11ShaderResourceView* GetPostFXSRV() { return pPostFXSRV; }
		ID3D11RenderTargetView* GetPostFXRTV() { return pPostFXRTV; }

		virtual void PresentSpecific() override;

		void InitDepthBuffer();

		void UpdateSize(int width, int height);

		void CreateRenderTarget();

		void CreateDepthStencil(int width, int height);

		void CreateShadowMap(int width, int height);

		void CreatePostFX(int width, int height);

		void SetViewPort(int width, int height);
		
		void ActiverMelangeAlpha();
		void DesactiverMelangeAlpha();

		void ActiverDepthBuffer();
		void DesactiverDepthBuffer();
	};
}

