#pragma once 
#include "stdafx.h" 
#include "dispositif.h" 

using namespace DirectX;
namespace PM3D
{
	class CTexture;
	// Classe : CObjet3D 
	// 
	// BUT : Classe de base de tous nos objets 3D 
	// 
	class CObjet3D
	{
	protected:
		XMMATRIX matWorld;
	public:
		virtual ~CObjet3D() = default;
		virtual void Anime(float tempsEcoule) {};
		virtual void Move(float x, float y, float z)
		{
			matWorld = XMMatrixMultiply(XMMatrixTranslation(x, y, z), matWorld);
		}
		virtual void Draw() {};
		virtual void SetTexture(CTexture* pTexture) {};
	};
} // namespace PM3D