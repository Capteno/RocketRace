#include "StdAfx.h"
#include "strsafe.h"
#include "dispositifd3d11.h"
#include "Texture.h"
#include "resource.h"
#include "util.h"
#include <string>
#include "DDSTextureLoader11.h"
//#include "DDSTextureLoader.h"
//using namespace UtilitairesDX;
using namespace DirectX;
namespace PM3D
{
	CTexture::CTexture()
	{
	}

	CTexture::~CTexture()
	{
		DXRelacher(m_Texture);
	}


	CTexture::CTexture(const std::wstring& filename, CDispositifD3D11*
		pDispositif)
		: m_Filename(filename)
		, m_Texture(nullptr)
	{
		ID3D11Device* pDevice = pDispositif->GetD3DDevice();
		// Charger la texture en ressource
		DXEssayer(CreateDDSTextureFromFile(pDevice,
			m_Filename.c_str(),
			nullptr,
			&m_Texture), 0);//DXE_FICHIERTEXTUREINTROUVABLE
	}

}