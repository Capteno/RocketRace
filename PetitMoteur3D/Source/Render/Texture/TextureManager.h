#pragma once
#include "Render/Texture/Texture.h"
#include <vector>
#include <memory>
namespace PM3D
{
	class DispositifD3D11;
	class TextureManager
	{
	public:
		static TextureManager& GetInstance() noexcept {
			static TextureManager instance;
			return instance;
		}
		Texture* GetNewTexture(const std::wstring& filename);
		Texture* GetNewTextureCubeMap(const std::wstring& filename);
		Texture* GetTexture(const std::wstring& filename) noexcept;

		void Cleanup() noexcept {
			for (auto& pTexture : ListeTextures)
				pTexture.release();

			ListeTextures.clear();
		}
	private:
		// Le tableau de textures
		std::vector<std::unique_ptr<Texture>> ListeTextures;
	};
} // namespace PM3D#pragma once
