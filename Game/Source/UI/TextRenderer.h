#pragma once
#include "Device/DeviceD3D11.h"
#include "Utils/DXCreate.h"

#include <gdiplus.h>

#include <memory>
#include <string.h>
#include <string>

#pragma comment(lib, "gdiplus.lib")
namespace RocketRace
{
	enum AlignmentLine { TOP, BOT, CENTERLINE };
	enum AlignmentCol { LEFT, RIGHT, CENTERCOL };

	constexpr Gdiplus::StringAlignment gdiAlignments[] =
	{
		Gdiplus::StringAlignmentNear,
		Gdiplus::StringAlignmentFar, 
		Gdiplus::StringAlignmentCenter
	};

	class TextRenderer
	{
	public:
		TextRenderer(DeviceD3D11* pDevice, int width, int height,
			Gdiplus::Font* _pFont, DirectX::XMINT4 brushColor, DirectX::XMINT4 backgroundColor);
		void Write(const std::wstring& s);
		void ChangeBrush(DirectX::XMINT4);
		void ChangeBackground(DirectX::XMINT4);

		void Align(AlignmentLine alignLine, AlignmentCol alignCol);

		ID3D11ShaderResourceView* GetTextureView() noexcept { return pTextureView.Get(); }
		static void Init();
		static void Close() noexcept;
		DeviceD3D11* pDeviceD3D11;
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
} // namespace RocketRace

