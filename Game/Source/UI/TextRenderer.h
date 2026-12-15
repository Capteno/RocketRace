#pragma once

#include "Device/DeviceD3D11.h"
#include "Utils/DXCreate.h"

#include <gdiplus.h>

#include <memory>
#include <string>

#pragma comment(lib, "gdiplus.lib")

namespace RocketRace
{
	enum class AlignmentLine { Top, Bottom, Center };
	enum class AlignmentCol { Left, Right, Center };

	// Indexé par AlignmentLine / AlignmentCol : Top/Left -> Near, Bottom/Right -> Far, Center -> Center
	constexpr Gdiplus::StringAlignment gdiAlignments[] =
	{
		Gdiplus::StringAlignmentNear,
		Gdiplus::StringAlignmentFar,
		Gdiplus::StringAlignmentCenter
	};

	class TextRenderer
	{
	private:
		// Ressources Direct3D
		DeviceD3D11* deviceD3D11;
		UINT texWidth;
		UINT texHeight;
		ComPtr<ID3D11Texture2D> texture;
		ComPtr<IDXGISurface1> surface;
		ComPtr<ID3D11ShaderResourceView> textureView;

		// Ressources GDI+ (police non possédée)
		Gdiplus::Font* font;
		std::unique_ptr<Gdiplus::Bitmap> charBitmap;
		std::unique_ptr<Gdiplus::Graphics> charGraphics;
		std::unique_ptr<Gdiplus::SolidBrush> blackBrush;
		Gdiplus::Color gdiBackgroundColor;

		// Jeton de démarrage de GDI+ (Init / Close)
		static ULONG_PTR token;
		Gdiplus::StringFormat stringFormat;

	public:
		// ===== Cycle de vie =====
		static void Init();
		static void Close() noexcept;

		TextRenderer(DeviceD3D11* device, int width, int height, Gdiplus::Font* newFont, DirectX::XMINT4 brushColor, DirectX::XMINT4 backgroundColor);

		// ===== Écriture et style =====
		void Write(const std::wstring& s);
		void ChangeBrush(DirectX::XMINT4);
		void ChangeBackground(DirectX::XMINT4);
		void Align(AlignmentLine alignLine, AlignmentCol alignCol);

		// ===== Accesseurs =====
		ID3D11ShaderResourceView* GetTextureView() noexcept { return textureView.Get(); }
	};
} // namespace RocketRace
