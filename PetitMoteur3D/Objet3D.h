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
		virtual void Draw() {};
		virtual void SetTexture(CTexture* pTexture) {};
		void UpdateMatWorld(XMMATRIX newMatWorld) {
			matWorld = newMatWorld;
		}
	};
} // namespace PM3D