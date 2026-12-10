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

	TextRenderer::TextRenderer(DeviceD3D11* device, int width,
		int height, Gdiplus::Font* newFont, DirectX::XMINT4 brushColor, DirectX::XMINT4 backgroundColor)
		: deviceD3D11(device)
		, texWidth(width)
		, texHeight(height)
		, font(newFont)
		, charBitmap(nullptr)
		, charGraphics(nullptr)
		, blackBrush(nullptr)
	{
		// Créer le bitmap et un objet GRAPHICS (un dessinateur)
		charBitmap = std::make_unique<Gdiplus::Bitmap>(texWidth, texHeight,
			PixelFormat32bppARGB);
		charGraphics = std::make_unique<Gdiplus::Graphics>(charBitmap.get());
		// Paramètres de l’objet Graphics
		charGraphics->SetCompositingMode(Gdiplus::CompositingModeSourceOver);
		charGraphics->SetCompositingQuality(Gdiplus::CompositingQualityHighSpeed);
		charGraphics->SetInterpolationMode(Gdiplus::InterpolationModeHighQuality);
		charGraphics->SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighSpeed);
		charGraphics->SetSmoothingMode(Gdiplus::SmoothingModeNone);
		charGraphics->SetPageUnit(Gdiplus::UnitPixel);
		Gdiplus::TextRenderingHint hint = Gdiplus::TextRenderingHintAntiAlias;
		//TextRenderingHintSystemDefault;
		charGraphics->SetTextRenderingHint(hint);
		// Un brosse noire pour le remplissage
		// Notez que la brosse aurait pu être passée
		// en paramètre pour plus de flexibilité (note de joris : c'est fait)
		blackBrush = std::make_unique<Gdiplus::SolidBrush>(ToGdiplusColor(brushColor));
		gdiBackgroundColor = ToGdiplusColor(backgroundColor);
		// On efface le bitmap (notez le NOIR TRANSPARENT...)
		charGraphics->Clear(gdiBackgroundColor);
		// Nous pourrions ici écrire une valeur initiale sur le bitmap
		// std ::wstring s=L"Valeur initiale";
		// charGraphics->DrawString( s.c_str(), s.size(), font, PointF( 0.0f, 0.0f ), blackBrush.get() );
		// Accéder aux bits du bitmap
		Gdiplus::BitmapData bmData;
		Gdiplus::Rect zone{0, 0, static_cast<INT>(texWidth), static_cast<INT>(texHeight)};
		charBitmap->LockBits(&zone, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bmData);
		// Création d’une texture de même dimension sur la carte graphique
		D3D11_TEXTURE2D_DESC texDesc;
		texDesc.Width = texWidth;
		texDesc.Height = texHeight;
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
		data.SysMemPitch = texWidth * 4;
		data.SysMemSlicePitch = 0;
		// Création de la texture à partir des données du bitmap
		texture = DXCreate::Texture2D(deviceD3D11->GetD3DDevice(), texDesc, &data, DXE_ERRORCREATIONTEXTURE);
		// Création d’un « resourve view » pour accéder facilement à la texture
		// (comme pour les sprites)
		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
		srvDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MipLevels = 1;
		srvDesc.Texture2D.MostDetailedMip = 0;
		textureView = DXCreate::ShaderResourceView(device->GetD3DDevice(), texture.Get(),
			&srvDesc, DXE_ERRORCREATIONSHADERRESOURCEVIEW);
		charBitmap->UnlockBits(&bmData);
	}

	void TextRenderer::Write(const std::wstring& s)
	{
		// Effacer
		charGraphics->Clear(gdiBackgroundColor);
		// Écrire le nouveau texte
		charGraphics->DrawString(s.c_str(), static_cast<int>(s.size()), font,
			Gdiplus::RectF(0, 0, static_cast<float>(texWidth), static_cast<float>(texHeight)), &stringFormat, blackBrush.get());
		// Transférer
		Gdiplus::BitmapData bmData; 
		Gdiplus::Rect zone{0, 0, static_cast<INT>(texWidth), static_cast<INT>(texHeight)};
		charBitmap->LockBits(&zone, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &bmData);

		deviceD3D11->GetImmediateContext()->UpdateSubresource(texture.Get(), 0, 0, bmData.Scan0, texWidth * 4, 0);
		charBitmap->UnlockBits(&bmData);
	}

	void TextRenderer::ChangeBrush(DirectX::XMINT4 color) { blackBrush->SetColor(ToGdiplusColor(color)); }
	void TextRenderer::ChangeBackground(DirectX::XMINT4 color) { gdiBackgroundColor = ToGdiplusColor(color); }

	void TextRenderer::Align(AlignmentLine alignLine, AlignmentCol alignCol)
	{
		stringFormat.SetLineAlignment(gdiAlignments[static_cast<size_t>(alignLine)]);
		stringFormat.SetAlignment(gdiAlignments[static_cast<size_t>(alignCol)]);
	}
}