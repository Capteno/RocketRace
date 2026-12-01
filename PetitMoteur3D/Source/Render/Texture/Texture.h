#pragma once

#include <string>
namespace PM3D
{
	class Texture
	{
	public:
		Texture() noexcept;
		Texture(const std::wstring& filename, bool autre);
		Texture(const std::wstring& filename);
		~Texture();

		const std::wstring& GetFilename() const noexcept { return m_Filename; }
		ID3D11ShaderResourceView* GetD3DTexture() noexcept { return m_Texture; }

	private:
		std::wstring m_Filename;
		ID3D11ShaderResourceView* m_Texture;
	};
}
