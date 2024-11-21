#pragma once 
#include "stdafx.h" 
#include "./dispositif/DispositifD3D11.h"
#include "Sommet.h"

#include <limits>
#include <vector>
#include <memory>
#include <string>

using namespace DirectX;
namespace PM3D
{
	struct BoundingBox {
		float xMin, xMax, yMin, yMax, zMin, zMax;
	};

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

		std::unique_ptr <BoundingBox> AABB;

		std::unique_ptr<Sommet[]> vertices;
		int nbSommets=0;

	public:
		virtual ~Objet3D() = default;

		virtual void Anime(float tempsEcoule) {};
		virtual void Draw() {};
		virtual void DrawShadowMap() {};
		virtual void SetTexture(Texture* pTexture) {};

		BoundingBox* GetBoundingBox() { return AABB.get(); }
		void SetBoundingBox(std::unique_ptr<BoundingBox> _AABB) { AABB = std::move(_AABB); }

		void InitBoundingBox(unsigned int nbrSommets) {
			
			nbSommets = nbrSommets;
			BoundingBox boundingBox = {
				-std::numeric_limits<float>::lowest(),	// xMin
				std::numeric_limits<float>::lowest(), 	// xMax
				-std::numeric_limits<float>::lowest(),	// yMin
				std::numeric_limits<float>::lowest(),	// yMax
				-std::numeric_limits<float>::lowest(),	// zMin
				std::numeric_limits<float>::lowest(),	// zMax
			};

			for (size_t i = 0; i < nbrSommets; ++i) { // creer AABB de l'objet avec les coordonnées maximales et minimales de ses sommets
				const Sommet vertex = vertices[i];
				const DirectX::XMFLOAT3& pos = vertex.GetPosition();
				XMMATRIX posMat;
				posMat._11 = pos.x;
				posMat._12 = pos.y;
				posMat._13 = pos.z;
				posMat._14 = 1;
				
				posMat = XMMatrixMultiply(posMat, matWorld);

				boundingBox.xMin = (((boundingBox.xMin) < (posMat._11)) ? (boundingBox.xMin) : (posMat._11));
				boundingBox.yMin = (((boundingBox.yMin) < (posMat._12)) ? (boundingBox.yMin) : (posMat._12));
				boundingBox.zMin = (((boundingBox.zMin) < (posMat._13)) ? (boundingBox.zMin) : (posMat._13));

				boundingBox.xMax = (((boundingBox.xMax) > (posMat._11)) ? (boundingBox.xMax) : (posMat._11));
				boundingBox.yMax = (((boundingBox.yMax) > (posMat._12)) ? (boundingBox.yMax) : (posMat._12));
				boundingBox.zMax = (((boundingBox.zMax) > (posMat._13)) ? (boundingBox.zMax) : (posMat._13));// beurk std::min marche pas
			}
			SetBoundingBox(std::make_unique<BoundingBox>(boundingBox));	
		}

		void UpdateMatWorld() {
			matWorld = matScaling * matRotation * matTranslation;
			InitBoundingBox(nbSommets);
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

		virtual int AjouterSpriteTexte(ID3D11ShaderResourceView* pTexture, int _x, int _y) { return 0; }
		virtual int AjouterSprite(std::string NomTexture, int _x, int _y, int _dx = 0, int _dy = 0) { return 0; }
		virtual void Hide(int key) {}
		virtual void Show(int key) {}
	};
} // namespace PM3D