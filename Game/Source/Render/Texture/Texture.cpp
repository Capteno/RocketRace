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

	Texture::Texture(const std::wstring& file)
		: filename(file)
	{
		ID3D11Device* device = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();
		// Charger la texture en ressource
		texture = DXCreate::DDSTexture(device, filename, DXE_TEXTUREFILENOTFOUND);
	}

	Texture::Texture(const std::wstring& file, bool /*autre*/)
		: filename(file)
	{
		ID3D11Device* device = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();
		// Charger la texture cube en ressource
		texture = DXCreate::DDSTextureCube(device, filename, DXE_TEXTUREFILENOTFOUND);
	}
}