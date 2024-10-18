#pragma once 
#include "Dispositif.h" 
#include "util.h"
namespace PM3D
{
	// 
	// Classe CDispositifD3D11 
	// 
	// BUT : Classe permettant d'implanter un dispositif de rendu 
	// Direct3D 
	// 
	class CDispositifD3D11 : public CDispositif
	{
	private:
		ID3D11Device* pD3DDevice;
		ID3D11DeviceContext* pImmediateContext;
		IDXGISwapChain* pSwapChain;
		ID3D11RenderTargetView* pRenderTargetView;

		// Pour le tampon de profondeur
		ID3D11Texture2D* pDepthTexture;
		ID3D11DepthStencilView* pDepthStencilView;
		void InitDepthBuffer();
		//int largeurEcran = 0;
		//int hauteurEcran = 0;

	public:
		CDispositifD3D11(const CDS_MODE cdsMode, const HWND hWnd);
		CDispositifD3D11::~CDispositifD3D11()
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

		void Clean();
		void ReClean();


		//virtual void Present() override;
		virtual void PresentSpecific() override;

		// Fonction d'accès aux membres protégés 
		ID3D11Device* GetD3DDevice() { return pD3DDevice; }
		ID3D11DeviceContext* GetImmediateContext() { return pImmediateContext; }
		IDXGISwapChain* GetSwapChain() { return pSwapChain; }
		ID3D11RenderTargetView* GetRenderTargetView() { return pRenderTargetView; }

		ID3D11DepthStencilView* GetDepthStencilView() { return pDepthStencilView; }
	protected:
		// Variables d’état
		ID3D11RasterizerState* mSolidCullBackRS;
	};
}

