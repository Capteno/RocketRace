#pragma once
#include "resource.h"
#include "Utils/DXCreate.h"

namespace RocketRace
{
	// Texture intermédiaire des post-effets : on y dessine (rtv), puis la passe suivante la lit (srv).
	struct RenderTarget
	{
		ComPtr<ID3D11RenderTargetView> rtv;
		ComPtr<ID3D11ShaderResourceView> srv;	// les vues gardent la texture en vie

		void Create(ID3D11Device* device, UINT width, UINT height)
		{
			D3D11_TEXTURE2D_DESC desc{};
			desc.Width = width;
			desc.Height = height;
			desc.MipLevels = 1;
			desc.ArraySize = 1;
			desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			desc.SampleDesc.Count = 1;
			desc.Usage = D3D11_USAGE_DEFAULT;
			desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

			const ComPtr<ID3D11Texture2D> texture = DXCreate::Texture2D(device, desc, nullptr, DXE_ERRORCREATIONTEXTURE);
			rtv = DXCreate::RenderTargetView(device, texture.Get(), nullptr, DXE_ERRORCREATIONRENDERTARGET);
			srv = DXCreate::ShaderResourceView(device, texture.Get(), nullptr, DXE_ERRORCREATIONSHADERRESOURCEVIEW);
		}
	};
}