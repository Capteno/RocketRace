#include "stdafx.h"
#include "Render/Texture/Texture.h"

#include "Core/WindowsEngine.h"
#include "Device/DeviceD3D11.h"
#include "Resources/resource.h"
#include "Utils/DXCreate.h"

#include <strsafe.h>

#include <string>
//#include "DDSTextureLoader.h"
namespace RocketRace
{
	Texture::Texture() noexcept
	{
	}

	Texture::Texture(const std::wstring& filename)
		: m_Filename(filename)
	{
		ID3D11Device* pDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();
		// Charger la texture en ressource
		m_Texture = DXCreate::DDSTexture(pDevice, m_Filename, DXE_TEXTUREFILENOTFOUND);
	}

	Texture::Texture(const std::wstring& filename, bool /*autre*/)
		: m_Filename(filename)
	{
		ID3D11Device* pDevice = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();
		// Charger la texture cube en ressource
		m_Texture = DXCreate::DDSTextureCube(pDevice, m_Filename, DXE_TEXTUREFILENOTFOUND);
	}
}