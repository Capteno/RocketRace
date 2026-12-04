#pragma once
#include "Dispositif/DispositifD3D11.h"
#include "Utils/DXCreate.h"

#include <gdiplus.h>

#include <memory>
#include <string.h>
#include <string>
#pragma comment(lib, "gdiplus.lib")
namespace PM3D
{
	class AfficheurTexte
	{
	public:
		AfficheurTexte(DispositifD3D11* pDispositif, int largeur, int hauteur,
			Gdiplus::Font* pPolice, DirectX::XMINT4 brushColor, DirectX::XMINT4 backgroundColor);
		void Ecrire(const std::wstring& s);
		void ChangeBrush(DirectX::XMINT4);
		void ChangeBackground(DirectX::XMINT4);
		void AlignTop();
		void AlignBot();
		void AlignCenterLine();
		void AlignCenterCol();
		void AlignRight();
		void AlignLeft();
		ID3D11ShaderResourceView* GetTextureView() noexcept { return pTextureView.Get(); }
		static void Init();
		static void Close() noexcept;
		DispositifD3D11* pDispo;
		UINT TexWidth;
		UINT TexHeight;
		ComPtr<ID3D11Texture2D> pTexture;
		ComPtr<IDXGISurface1> pSurface;
		ComPtr<ID3D11ShaderResourceView> pTextureView;
		
		Gdiplus::Font* pFont;
		std::unique_ptr<Gdiplus::Bitmap> pCharBitmap;
		std::unique_ptr<Gdiplus::Graphics> pCharGraphics;
		std::unique_ptr<Gdiplus::SolidBrush> pBlackBrush;
		Gdiplus::Color pBackgroundColor;
		// Variables statiques pour GDI+
		static ULONG_PTR token;
		Gdiplus::StringFormat stringFormat;
	};
} // namespace PM3D

