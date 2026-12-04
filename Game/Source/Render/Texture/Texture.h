#pragma once

#include "Utils/DXCreate.h"

#include <string>
namespace RocketRace
{
	class Texture
	{
	public:
		Texture() noexcept;
		Texture(const std::wstring& filename, bool other);
		Texture(const std::wstring& filename);
		Texture(const Texture&) = delete;				// une texture = un fichier chargé une fois (TextureManager)
		Texture& operator=(const Texture&) = delete;

		const std::wstring& GetFilename() const noexcept { return m_Filename; }
		ID3D11ShaderResourceView* GetD3DTexture() noexcept { return m_Texture.Get(); }

	private:
		std::wstring m_Filename;
		ComPtr<ID3D11ShaderResourceView> m_Texture;
	};
}
