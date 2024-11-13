#pragma once
#include "stdafx.h" 
#include <string.h>
#include "DispositifD3D11.h"
#include <gdiplus.h>
#include "Texture.h"


#include <string>
#include <memory>
#pragma comment(lib, "gdiplus.lib")
namespace PM3D
{
	class AfficheurTexte
	{
	public:
		AfficheurTexte(DispositifD3D11* pDispositif, int largeur, int hauteur,
			Gdiplus::Font* pPolice, std::string NomTexture);
		~AfficheurTexte();
		void Ecrire(const std::wstring& s);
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
		// Variables statiques pour GDI+
		static ULONG_PTR token;
	};
} // namespace PM3D

