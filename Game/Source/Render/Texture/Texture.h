#pragma once

#include "Utils/DXCreate.h"

#include <string>
namespace RocketRace
{
	class Texture
	{
	public:
		Texture() noexcept;
		Texture(const std::wstring& file, bool isCubeMap);
		Texture(const std::wstring& file);
		Texture(const Texture&) = delete;				// une texture = un fichier chargé une fois (TextureManager)
		Texture& operator=(const Texture&) = delete;

		const std::wstring& GetFilename() const noexcept { return filename; }
		ID3D11ShaderResourceView* GetD3DTexture() noexcept { return texture.Get(); }

	private:
		std::wstring filename;
		ComPtr<ID3D11ShaderResourceView> texture;
	};
}
