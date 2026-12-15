#pragma once
#include "Render/Texture/Texture.h"
#include "Utils/Singleton.h"

#include <string>
#include <unordered_map>

namespace RocketRace
{
	class TextureManager : public Singleton<TextureManager>
	{
	public:
		// Charge le fichier seulement s'il n'est pas déjà en cache
		Texture* Get(const std::wstring& filename, bool isCubeMap = false) {
			return &textures.try_emplace(filename, filename, isCubeMap).first->second;
		}

	private:
		std::unordered_map<std::wstring, Texture> textures;	// les pointeurs restent valides même quand la table s'agrandit
	};
} // namespace RocketRace
