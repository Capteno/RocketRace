#include "stdafx.h"
#include "Core/MoteurWindows.h"
#include "strsafe.h"
#include "Dispositif/DispositifD3D11.h"
#include "Render/Texture/Texture.h"
#include "Ressource/resource.h"
#include "Utils/util.h"
#include <string>
#include "DDSTextureLoader11.h"
//#include "DDSTextureLoader.h"
//using namespace UtilitairesDX;
using namespace DirectX;
namespace PM3D
{
	Texture::Texture() noexcept
	{
	}

	Texture::~Texture()
	{
		DXRelacher(m_Texture);
	}


	Texture::Texture(const std::wstring& filename)
		: m_Filename(filename)
		, m_Texture(nullptr)
	{
		ID3D11Device* pDevice = MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice();
		// Charger la texture en ressource
		DXEssayer(CreateDDSTextureFromFile(pDevice,
			m_Filename.c_str(),
			nullptr,
			&m_Texture), DXE_FICHIERTEXTUREINTROUVABLE);
	}

	Texture::Texture(const std::wstring& filename, bool autre)
		: m_Filename(filename)
		, m_Texture(nullptr)
	{

		D3D11_USAGE usage = D3D11_USAGE_DEFAULT;
		unsigned int bindFlags = D3D11_BIND_SHADER_RESOURCE;
		unsigned int cpuAccessFlags = 0;
		unsigned int miscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;
		DDS_LOADER_FLAGS loadFlags = DDS_LOADER_DEFAULT;

		ID3D11Device* pDevice = MoteurWindows::GetInstance().GetDispositif()->GetD3DDevice();
		// Charger la texture en ressource
		DXEssayer(CreateDDSTextureFromFileEx(pDevice,
			m_Filename.c_str(),
			0,
			usage,
			bindFlags,
			cpuAccessFlags,
			miscFlags,
			loadFlags,
			nullptr,
			&m_Texture), DXE_FICHIERTEXTUREINTROUVABLE);
	}
}