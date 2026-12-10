#pragma once

#include "Utils/DXCreate.h"

#include <string>
namespace RocketRace
{
	class Texture
	{
	public:
		Texture(const std::wstring& file, bool isCubeMap);
		Texture(const Texture&) = delete;				// une texture = un fichier chargé une fois (TextureManager)
		Texture& operator=(const Texture&) = delete;

		ID3D11ShaderResourceView* GetD3DTexture() noexcept { return texture.Get(); }

	private:
		ComPtr<ID3D11ShaderResourceView> texture;
	};
}
