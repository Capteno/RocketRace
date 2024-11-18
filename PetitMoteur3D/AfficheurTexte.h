#pragma once
#include "stdafx.h" 
#include <string.h>
#include "./Dispositif/DispositifD3D11.h"
#include <gdiplus.h>
#include "Texture.h"
#include "d3dx11effect.h"
#include "Objet3D.h"


#include <string>
#include <memory>
#pragma comment(lib, "gdiplus.lib")
namespace PM3D
{
	class AfficheurTexte
	{
	public:
		AfficheurTexte(DispositifD3D11* pDispositif, int largeur, int hauteur,
			Gdiplus::Font* pPolice, XMINT4 brushColor, XMINT4 backgroundColor);
		~AfficheurTexte();
		void Ecrire(const std::wstring& s);
		void ChangeBrush(XMINT4);
		void ChangeBackground(XMINT4);
		void AlignTop();
		void AlignBot();
		void AlignCenterLine();
		void AlignCenterCol();
		void AlignRight();
		void AlignLeft();
		ID3D11ShaderResourceView* GetTextureView() { return pTextureView; }
		static void Init();
		static void Close();
	private:
		UINT TexWidth;
		UINT TexHeight;
		ID3D11Texture2D* pTexture;
		IDXGISurface1* pSurface;
		ID3D11ShaderResourceView* pTextureView;
		DispositifD3D11* pDispo;
		Gdiplus::Font* pFont;
		std::unique_ptr<Gdiplus::Bitmap> pCharBitmap;
		std::unique_ptr<Gdiplus::Graphics> pCharGraphics;
		std::unique_ptr<Gdiplus::SolidBrush> pBlackBrush;
		Gdiplus::Color pBackgroundColor;
		// Variables statiques pour GDI+
		static ULONG_PTR token;
		Gdiplus::StringFormat* stringFormat;
	};
} // namespace PM3D

