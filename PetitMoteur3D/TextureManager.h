#pragma once
#include "texture.h"
#include <vector>
#include <memory>
namespace PM3D
{
	class DispositifD3D11;
	class TextureManager
	{
	public:
		static TextureManager& GetInstance() {
			static TextureManager instance;
			return instance;
		}
		Texture* const GetNewTexture(const std::wstring& filename,
			DispositifD3D11* pDispositif);
		Texture* const GetNewTextureCubeMap(const std::wstring& filename,
			DispositifD3D11* pDispositif);
		Texture* const GetTexture(const std::wstring& filename);

		void Cleanup() {
			for (auto& pTexture : ListeTextures)
				pTexture.release();

			ListeTextures.clear();
		}
	private:
		// Le tableau de textures
		std::vector<std::unique_ptr<Texture>> ListeTextures;
	};
} // namespace PM3D#pragma once
