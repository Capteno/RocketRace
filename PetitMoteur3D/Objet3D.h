#pragma once 
#include "stdafx.h" 
#include "dispositif.h" 

using namespace DirectX;
namespace PM3D
{
	class Texture;
	// Classe : CObjet3D 
	// 
	// BUT : Classe de base de tous nos objets 3D 
	// 
	class Objet3D {
	protected:
		XMMATRIX matWorld;
	public:
		virtual ~Objet3D() = default;
		virtual void Anime(float tempsEcoule) {};
		virtual void Draw() {};
		virtual void SetTexture(Texture* pTexture) {};
		void UpdateMatWorld(XMMATRIX newMatWorld) {
			matWorld = newMatWorld;
		}
	};
} // namespace PM3D