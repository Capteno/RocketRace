#pragma once 
#include "stdafx.h" 
#include "./dispositif/Dispositif.h"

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

		virtual void AjouterSpriteTexte(ID3D11ShaderResourceView* pTexture, int _x, int _y){}
	};
} // namespace PM3D