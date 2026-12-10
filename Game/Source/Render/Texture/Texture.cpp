#include "stdafx.h"
#include "Render/Texture/Texture.h"

#include "Core/WindowsEngine.h"
#include "Device/DeviceD3D11.h"
#include "resource.h"
#include "Utils/DXCreate.h"

#include <strsafe.h>

#include <string>
//#include "DDSTextureLoader.h"
namespace RocketRace
{
	Texture::Texture(const std::wstring& file, bool isCubeMap)
	{
		ID3D11Device* device = WindowsEngine::GetInstance().GetDevice()->GetD3DDevice();
		texture = isCubeMap ? DXCreate::DDSTextureCube(device, file, DXE_TEXTUREFILENOTFOUND)
		                    : DXCreate::DDSTexture(device, file, DXE_TEXTUREFILENOTFOUND);
	}
}