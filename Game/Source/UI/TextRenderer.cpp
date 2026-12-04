#include "stdafx.h"
#include "UI/TextRenderer.h"

#include "Device/DeviceD3D11.h"
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <gdiplus.h>

#include <memory>
#include <string>

namespace RocketRace
{
	namespace
	{
		// XMINT4 (ARGB en int) -> couleur GDI+ (octets)
		Gdiplus::Color ToGdiplusColor(DirectX::XMINT4 c) noexcept
		{
			return Gdiplus::Color(static_cast<BYTE>(c.x), static_cast<BYTE>(c.y), static_cast<BYTE>(c.z), static_cast<BYTE>(c.w));
		}
	}

	ULONG_PTR TextRenderer::token = 0;
	void TextRenderer::Init()
	{
		Gdiplus::GdiplusStartupInput startupInput(0, TRUE, TRUE);
		Gdiplus::GdiplusStartupOutput startupOutput;
		GdiplusStartup(&token, &startupInput, &startupOutput);
	}

	void TextRenderer::Close() noexcept
	{
		Gdiplus::GdiplusShutdown(token);
	}

	TextRenderer::TextRenderer(DeviceD3D11* pDevice, int width,
		int height, Gdiplus::Font* _pFont, DirectX::XMINT4 brushColor, DirectX::XMINT4 backgroundColor)
		: pDeviceD3D11(pDevice)
		, TexWidth(width)
		, TexHeight(height)
		, pFont(_pFont)
		, pCharBitmap(nullptr)
		, pCharGraphics(nullptr)
		, pBlackBrush(nullptr)
	{
		// Créer le bitmap et un objet GRAPHICS (un dessinateur)
		pCharBitmap = std::make_unique<Gdiplus::Bitmap>(TexWidth, TexHeight,
			PixelFormat32bppARGB);
		pCharGraphics = std::make_unique<Gdiplus::Graphics>(pCharBitmap.get());
		// Paramètres de l’objet Graphics
		pCharGraphics->SetCompositingMode(Gdiplus::CompositingModeSourceOver);
		pCharGraphics->SetCompositingQuality(Gdiplus::CompositingQualityHighSpeed);
		pCharGraphics->SetInterpolationMode(Gdiplus::InterpolationModeHighQuality);
		pCharGraphics->SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighSpeed);
		pCharGraphics->SetSmoothingMode(Gdiplus::SmoothingModeNone);
		pCharGraphics->SetPageUnit(Gdiplus::UnitPixel);
		Gdiplus::TextRenderingHint hint = Gdiplus::TextRenderingHintAntiAlias;
		//TextRenderingHintSystemDefault;
		pCharGraphics->SetTextRenderingHint(hint);
		// Un brosse noire pour le remplissage
		// Notez que la brosse aurait pu être passée
		// en paramètre pour plus de flexibilité (note de joris : c'est fait)
		pBlackBrush = std::make_unique<Gdiplus::SolidBrush>(ToGdiplusColor(brushColor));
		pBackgroundColor = ToGdiplusColor(backgroundColor);
		// On efface le bitmap (notez le NOIR TRANSPARENT...)
		pCharGraphics->Clear(pBackgroundColor);
		// Nous pourrions ici écrire une valeur initiale sur le bitmap
		// std ::wstring s=L"Valeur initiale";
		// pCharGraphics->DrawString( s.c_str(), s.size(), pFont, PointF( 0.0f, 0.0f ), pBlackBrush.get() );
		// Accéder aux bits du bitmap
		Gdiplus::BitmapData bmData;
		Gdiplus::Rect zone{0, 0, static_cast<INT>(TexWidth), static_cast<INT>(TexHeight)};
		pCharBitmap->LockBits(&zone, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bmData);
		// Création d’une texture de même dimension sur la carte graphique
		D3D11_TEXTURE2D_DESC texDesc;
		texDesc.Width = TexWidth;
		texDesc.Height = TexHeight;
		texDesc.MipLevels = 1;
		texDesc.ArraySize = 1;
		texDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
		texDesc.SampleDesc.Count = 1;
		texDesc.SampleDesc.Quality = 0; texDesc.Usage = D3D11_USAGE_DEFAULT;
		texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
		texDesc.CPUAccessFlags = 0;
		texDesc.MiscFlags = 0;
		D3D11_SUBRESOURCE_DATA data;
		data.pSysMem = bmData.Scan0;
		data.SysMemPitch = TexWidth * 4;
		data.SysMemSlicePitch = 0;
		// Création de la texture à partir des données du bitmap
		pTexture = DXCreate::Texture2D(pDeviceD3D11->GetD3DDevice(), texDesc, &data, DXE_ERRORCREATIONTEXTURE);
		// Création d’un « resourve view » pour accéder facilement à la texture
		// (comme pour les sprites)
		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
		srvDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MipLevels = 1;
		srvDesc.Texture2D.MostDetailedMip = 0;
		pTextureView = DXCreate::ShaderResourceView(pDevice->GetD3DDevice(), pTexture.Get(),
			&srvDesc, DXE_ERRORCREATIONSHADERRESOURCEVIEW);
		pCharBitmap->UnlockBits(&bmData);
	}

	void TextRenderer::Write(const std::wstring& s)
	{
		// Effacer
		pCharGraphics->Clear(pBackgroundColor);
		// Écrire le nouveau texte
		pCharGraphics->DrawString(s.c_str(), static_cast<int>(s.size()), pFont,
			Gdiplus::RectF(0, 0, static_cast<float>(TexWidth), static_cast<float>(TexHeight)), &stringFormat, pBlackBrush.get());
		// Transférer
		Gdiplus::BitmapData bmData; 
		Gdiplus::Rect zone{0, 0, static_cast<INT>(TexWidth), static_cast<INT>(TexHeight)};
		pCharBitmap->LockBits(&zone, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bmData);

		pDeviceD3D11->GetImmediateContext()->UpdateSubresource(pTexture.Get(), 0, 0,
			bmData.Scan0, TexWidth * 4, 0);
		pCharBitmap->UnlockBits(&bmData);
	}

	void TextRenderer::ChangeBrush(DirectX::XMINT4 color) { pBlackBrush->SetColor(ToGdiplusColor(color)); }
	void TextRenderer::ChangeBackground(DirectX::XMINT4 color) { pBackgroundColor = ToGdiplusColor(color); }

	void TextRenderer::AlignTop() {
		stringFormat.SetLineAlignment(Gdiplus::StringAlignmentNear);
	}
	void TextRenderer::AlignBot() {
		stringFormat.SetLineAlignment(Gdiplus::StringAlignmentFar);
	}
	void TextRenderer::AlignCenterLine() {
		stringFormat.SetLineAlignment(Gdiplus::StringAlignmentCenter);
	}
	void TextRenderer::AlignCenterCol() {
		stringFormat.SetAlignment(Gdiplus::StringAlignmentCenter);
	}
	void TextRenderer::AlignRight() {
		stringFormat.SetAlignment(Gdiplus::StringAlignmentFar);
	}
	void TextRenderer::AlignLeft() {
		stringFormat.SetAlignment(Gdiplus::StringAlignmentNear);
	}
}