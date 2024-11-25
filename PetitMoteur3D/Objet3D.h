#pragma once 
#include "stdafx.h" 
#include "./dispositif/DispositifD3D11.h"
#include "Sommet.h"
#include "d3dx11effect.h"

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
		XMMATRIX matWorld = XMMatrixIdentity();
		XMMATRIX matScaling = XMMatrixIdentity();
		XMMATRIX matRotation = XMMatrixIdentity();
		XMMATRIX matTranslation = XMMatrixIdentity();

		std::unique_ptr <BoundingBox> AABB;

		std::unique_ptr<Sommet[]> vertices;
		int nbSommets=0;

		ID3D11SamplerState* pSampleState = nullptr;
		DispositifD3D11* pDispositif = nullptr;

		// Pour l'objet 3D
		ID3D11Buffer* pVertexBuffer = nullptr;
		ID3D11Buffer* pIndexBuffer = nullptr;

		// Pour les effets et shaders
		ID3D11Buffer* pConstantBuffer = nullptr;
		ID3D11InputLayout* pVertexLayout = nullptr;

		// Pour les ombres
		ID3DX11Effect* pEffet = nullptr;
		ID3DX11EffectTechnique* pTechnique = nullptr;
		ID3DX11EffectPass* pPasse = nullptr;

		// Pour les ombres
		ID3DX11Effect* pEffetSM = nullptr;
		ID3DX11EffectTechnique* pTechniqueSM = nullptr;
		ID3DX11EffectPass* pPasseSM = nullptr;

	public:

		XMMATRIX GetMatRot() { return matRotation; }
		XMMATRIX GetMatWorld() { return matWorld; }

		Objet3D();
		virtual ~Objet3D() {
			DXRelacher(pVertexBuffer);
			DXRelacher(pIndexBuffer);
			DXRelacher(pConstantBuffer);
			DXRelacher(pVertexLayout);
			DXRelacher(pEffet);
			DXRelacher(pEffetSM);
			DXRelacher(pSampleState);
		}

		virtual void Anime(float tempsEcoule) {};
		virtual void Draw() {};
		virtual void DrawShadowMap() {};
		virtual void DrawMiniMap() {};
		virtual void SetTexture(Texture* pTexture) {};

		BoundingBox* GetBoundingBox() { return AABB.get(); }
		void SetBoundingBox(std::unique_ptr<BoundingBox> _AABB) { AABB = std::move(_AABB); }

		void InitBoundingBox(unsigned int nbrSommets);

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

		void CreateSamplerState();

		virtual int AjouterSpriteTexte(ID3D11ShaderResourceView* pTexture, int _x, int _y) { return 0; }
		virtual int AjouterSprite(std::string NomTexture, int _x, int _y, int _dx = 0, int _dy = 0) { return 0; }

		virtual void Hide(int key) {}
		virtual void Show(int key) {}
	};
} // namespace PM3D