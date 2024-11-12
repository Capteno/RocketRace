#pragma once 
#include "Dispositif.h" 
#include "util.h"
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

		// Pour le tampon de profondeur
		ID3D11Texture2D* pDepthTexture;
		ID3D11DepthStencilView* pDepthStencilView;
		ID3D11DepthStencilState* pDepthStencilState;

		void InitDepthBuffer();

	public:
		DispositifD3D11(const CDS_MODE cdsMode, const HWND hWnd);
		~DispositifD3D11();

		void Relacher();

		//virtual void Present() override;
		virtual void PresentSpecific() override;

		// Fonction d'accès aux membres protégés 
		ID3D11Device* GetD3DDevice() { return pD3DDevice; }
		ID3D11DeviceContext* GetImmediateContext() { return pImmediateContext; }
		IDXGISwapChain* GetSwapChain() { return pSwapChain; }
		ID3D11RenderTargetView* GetRenderTargetView() { return pRenderTargetView; }
		ID3D11DepthStencilView* GetDepthStencilView() { return pDepthStencilView; }
		ID3D11DepthStencilState* GetDepthStencilState() { return pDepthStencilState; }
	protected:
		// Variables d’état
		ID3D11RasterizerState* mSolidCullBackRS;
	};
}

