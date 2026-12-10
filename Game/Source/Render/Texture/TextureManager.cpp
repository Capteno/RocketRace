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
		Texture* texture = GetTexture(filename);
		// Si non, on la crée
		if (!texture)
		{
			auto newTexture = std::make_unique<Texture>(filename);
			texture = newTexture.get();
			// Puis, il est ajouté à la scène
			textureList.push_back(std::move(newTexture));
		}
		assert(texture);
		return texture;
	}

	Texture* TextureManager::GetNewTextureCubeMap(const std::wstring&
		filename)
	{
		// On vérifie si la texture est déjà dans notre liste
		Texture* texture = GetTexture(filename);
		// Si non, on la crée
		if (!texture)
		{
			auto newTexture = std::make_unique<Texture>(filename, true);
			texture = newTexture.get();
			// Puis, il est ajouté à la scène
			textureList.push_back(std::move(newTexture));
		}
		assert(texture);
		return texture;
	}

	Texture* TextureManager::GetTexture(const std::wstring&
		filename) noexcept
	{
		Texture* texture = nullptr;
		for (auto& newTexture : textureList)
		{
			if (newTexture->GetFilename() == filename)
			{
				texture = newTexture.get();
				break;
			}
		}
		return texture;
	}
} // namespace RocketRace