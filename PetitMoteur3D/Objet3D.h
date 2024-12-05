#pragma once 
#include "stdafx.h" 
#include "./dispositif/DispositifD3D11.h"
#include "Sommet.h"
#include "ParticleType.h"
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
		std::unique_ptr <BoundingBox> AABBWorld;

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

		struct ShadersParams // toujours un multiple de 16 pour les constantes
		{
			XMMATRIX	matWorldViewProj;		// la matrice totale
			XMMATRIX	matSunWorldViewProj;	// la matrice totale
			XMMATRIX	matMoonWorldViewProj;	// la matrice totale
			XMMATRIX	matWorld;				// matrice de transformation dans le monde
			
			XMVECTOR	vCamera;				// la position de la caméra

			XMVECTOR	vLumiere;				// la position de la source d’éclairage (Point)
			XMVECTOR	vAEcl;					// la valeur ambiante de l’éclairage
			XMVECTOR	vDEcl;					// la valeur diffuse de l’éclairage
			XMVECTOR	vSEcl;					// la valeur spéculaire de l’éclairage

			XMVECTOR	vLumiere2;				// la position de la source d’éclairage (Point)
			XMVECTOR	vAEcl2;					// la valeur ambiante de l’éclairage
			XMVECTOR	vDEcl2;					// la valeur diffuse de l’éclairage
			XMVECTOR	vSEcl2;					// la valeur spéculaire de l’éclairage

			XMVECTOR	vAMat;					// la valeur ambiante du matériau
			XMVECTOR	vDMat;					// la valeur diffuse du matériau
			XMVECTOR	vSMat;					// la valeur spéculaire du matériau

			float		puissance;				// la puissance de spécularité
			int			bTex;					// Texture ou materiau
			XMFLOAT2	remplissage;			// Ne sert à rien, garanti le multiple de 16
		};

		struct ShadowMapShadersParams
		{
			XMMATRIX	matLightWorldViewProj;	// la matrice totale
		};

	public:

		XMMATRIX GetMatRot() { return matRotation; }
		XMMATRIX GetMatWorld() { return matWorld; }

		Objet3D();
		virtual ~Objet3D() {
			DXRelacher(pVertexBuffer);
			DXRelacher(pIndexBuffer);
			DXRelacher(pConstantBuffer);
			DXRelacher(pVertexLayout);
			DXRelacher(pSampleState);
		}

		virtual void Anime(float tempsEcoule) {};
		virtual void InitEffet();
		virtual void Draw() {};
		virtual void DrawShadowMap(STypeLight::Enum typeLight) {};
		virtual void SetTexture(Texture* pTexture) {};

		BoundingBox* GetBoundingBox() { return AABBWorld.get(); }
		void SetBoundingBox(std::unique_ptr<BoundingBox> _AABB) { AABB = std::move(_AABB); }
		void SetBoundingBoxWorld(std::unique_ptr<BoundingBox> _AABB) { AABBWorld = std::move(_AABB); }

		void InitBoundingBox(unsigned int nbrSommets);
		void UpdateBoundingBoxWorld();

		void UpdateMatWorld() {
			matWorld = matScaling * matRotation * matTranslation;
			UpdateBoundingBoxWorld();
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
		virtual int AjouterPanneau(const std::string& NomTexture, const XMFLOAT3& _position,
			float _dx = 0.0f, float _dy = 0.0f){ return 0; }
		virtual void ClearSprites() {};
		virtual void Hide(int key) {}
		virtual void Show(int key) {}
		virtual void UpdateBuffers(ParticleType* m_particleList, int m_currentParticleCount, float m_particleSize) {}
	};
} // namespace PM3D