#include "stdafx.h"
#include "Render/Texture/TextureManager.h"

#include "Render/Texture/Texture.h"

#include <memory>
#include <string>
namespace RocketRace
{
	Texture* TextureManager::GetNewTexture(const std::wstring&
		filename)
	{
		// On vérifie si la texture est déjà dans notre liste
		Texture* pTexture = GetTexture(filename);
		// Si non, on la crée
		if (!pTexture)
		{
			auto texture = std::make_unique<Texture>(filename);
			pTexture = texture.get();
			// Puis, il est ajouté à la scène
			TextureList.push_back(std::move(texture));
		}
		assert(pTexture);
		return pTexture;
	}

	Texture* TextureManager::GetNewTextureCubeMap(const std::wstring&
		filename)
	{
		// On vérifie si la texture est déjà dans notre liste
		Texture* pTexture = GetTexture(filename);
		// Si non, on la crée
		if (!pTexture)
		{
			auto texture = std::make_unique<Texture>(filename, true);
			pTexture = texture.get();
			// Puis, il est ajouté à la scène
			TextureList.push_back(std::move(texture));
		}
		assert(pTexture);
		return pTexture;
	}

	Texture* TextureManager::GetTexture(const std::wstring&
		filename) noexcept
	{
		Texture* pTexture = nullptr;
		for (auto& texture : TextureList)
		{
			if (texture->GetFilename() == filename)
			{
				pTexture = texture.get();
				break;
			}
		}
		return pTexture;
	}
} // namespace RocketRace