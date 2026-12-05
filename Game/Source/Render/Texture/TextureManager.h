#pragma once
#include "Render/Texture/Texture.h"
#include "Utils/Singleton.h"

#include <memory>
#include <string>
#include <vector>
namespace RocketRace
{
	class DeviceD3D11;
	class TextureManager : public Singleton<TextureManager>
	{
	public:
		Texture* GetNewTexture(const std::wstring& filename);
		Texture* GetNewTextureCubeMap(const std::wstring& filename);
		Texture* GetTexture(const std::wstring& filename) noexcept;

	private:
		// Le tableau de textures
		std::vector<std::unique_ptr<Texture>> TextureList;
	};
} // namespace RocketRace#pragma once
