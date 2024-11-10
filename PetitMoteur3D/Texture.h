#pragma once

#include <string>
namespace PM3D
{
	class Texture
	{
	public:
		Texture();
		Texture(const std::wstring& filename, DispositifD3D11* pDispositif, bool autre);
		Texture(const std::wstring& filename, DispositifD3D11* pDispositif);
		~Texture();

		const std::wstring& GetFilename() const { return m_Filename; }
		ID3D11ShaderResourceView* GetD3DTexture() { return m_Texture; }

	private:
		std::wstring m_Filename;
		ID3D11ShaderResourceView* m_Texture;
	};
}
