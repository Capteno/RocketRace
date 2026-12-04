#include "stdafx.h"
#include "Render/Texture/Texture.h"

#include "Core/MoteurWindows.h"
#include "Dispositif/DispositifD3D11.h"
#include "Ressource/resource.h"
#include "Utils/DXCreate.h"

#include <strsafe.h>

#include <string>
//#include "DDSTextureLoader.h"
namespace PM3D
{
	Texture::Texture() noexcept
	{
	}

	Texture::Texture(const std::wstring& filename)
		: m_Filename(filename)
	{
		ID3D11Device* pDevice = MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice();
		// Charger la texture en ressource
		m_Texture = DXCreate::DDSTexture(pDevice, m_Filename, DXE_FICHIERTEXTUREINTROUVABLE);
	}

	Texture::Texture(const std::wstring& filename, bool /*autre*/)
		: m_Filename(filename)
	{
		ID3D11Device* pDevice = MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice();
		// Charger la texture cube en ressource
		m_Texture = DXCreate::DDSTextureCube(pDevice, m_Filename, DXE_FICHIERTEXTUREINTROUVABLE);
	}
}