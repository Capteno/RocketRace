#pragma once
#include "Render/Texture/Texture.h"

#include <memory>
#include <string>
#include <vector>
namespace RocketRace
{
	class DeviceD3D11;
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
			TextureList.clear();
		}
	private:
		// Le tableau de textures
		std::vector<std::unique_ptr<Texture>> TextureList;
	};
} // namespace RocketRace#pragma once
