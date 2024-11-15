#include "stdafx.h"
#include "Dispositif/dispositifD3D11.h"
#include "GestionnaireDeTextures.h"
#include <string>
namespace PM3D
{
	Texture* const GestionnaireDeTextures::GetNewTexture(const std::wstring&
		filename, DispositifD3D11* pDispositif)
	{
		// On vérifie si la texture est déjà dans notre liste
		Texture* pTexture = GetTexture(filename);
		// Si non, on la crée
		if (!pTexture)
		{
			auto texture = std::make_unique<Texture>(filename, pDispositif);
			pTexture = texture.get();
			// Puis, il est ajouté à la scène
			ListeTextures.push_back(std::move(texture));
		}
		assert(pTexture);
		return pTexture;
	}

	Texture* const GestionnaireDeTextures::GetNewTexture2(const std::wstring&
		filename, DispositifD3D11* pDispositif)
	{
		// On vérifie si la texture est déjà dans notre liste
		Texture* pTexture = GetTexture(filename);
		// Si non, on la crée
		if (!pTexture)
		{
			auto texture = std::make_unique<Texture>(filename, pDispositif, true);
			pTexture = texture.get();
			// Puis, il est ajouté à la scène
			ListeTextures.push_back(std::move(texture));
		}
		assert(pTexture);
		return pTexture;
	}

	Texture* const GestionnaireDeTextures::GetTexture(const std::wstring&
		filename)
	{
		Texture* pTexture = nullptr;
		for (auto& texture : ListeTextures)
		{
			if (texture->GetFilename() == filename)
			{
				pTexture = texture.get();
				break;
			}
		}
		return pTexture;
	}
} // namespace PM3D