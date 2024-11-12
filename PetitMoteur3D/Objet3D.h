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
		XMMATRIX matScaling = XMMatrixIdentity();
		XMMATRIX matRotation = XMMatrixIdentity();
		XMMATRIX matTranslation = XMMatrixIdentity();
	public:
		virtual ~Objet3D() = default;
		virtual void Anime(float tempsEcoule) {};
		virtual void Draw() {};
		virtual void SetTexture(Texture* pTexture) {};


		void UpdateMatWorld() {
			matWorld = matScaling * matRotation * matTranslation;
		}

		void UpdateMatWorld(XMMATRIX newMatWorld) {
			matWorld = newMatWorld;
		}


		void UpdateMatScaling(XMMATRIX newMatScaling) {
			matScaling = newMatScaling;
			UpdateMatWorld();
		}

		void UpdateMatRotation(XMMATRIX newMatRotation) {
			matRotation = newMatRotation;
			UpdateMatWorld();
		}

		void UpdateMatTranslation(XMMATRIX newMatTranslation) {
			matTranslation = newMatTranslation;
			UpdateMatWorld();
		}
	};
} // namespace PM3D