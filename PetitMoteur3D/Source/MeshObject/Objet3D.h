#pragma once 
#include "stdafx.h" 
#include "Dispositif/DispositifD3D11.h"
#include "MeshObject/Sommet.h"
#include "Utils/Constantes.h"
#include "Particle/ParticleType.h"
#include "d3dx11effect.h"
#include "Light/LightParams.h"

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
		size_t nbSommets = 0;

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
		ID3DX11EffectPass* pPasseSMSpot = nullptr;
		ID3DX11EffectPass* pPasseSMProj = nullptr;

		struct ShadersParams // toujours un multiple de 16 pour les constantes
		{
			XMMATRIX	matWorldViewProj;		// la matrice totale
			XMMATRIX	matWorld;				// matrice de transformation dans le monde
			
			XMVECTOR	vCamera;				// la position de la caméra

			LightParams lights[NB_LIGHTS];		// les paramètres des lumières

			XMVECTOR	vAMat;					// la valeur ambiante du matériau
			XMVECTOR	vDMat;					// la valeur diffuse du matériau
			XMVECTOR	vSMat;					// la valeur spéculaire du matériau

			float		puissance;				// la puissance de spécularité
			float		bTex;					// Texture ou materiau
			XMFLOAT2	remplissage;			// Ne sert à rien, garanti le multiple de 16
		};

		struct ShadowMapShadersParams
		{
			XMMATRIX	matLightWorldViewProj;	// la matrice totale
		};

	public:

		XMMATRIX GetMatRot() noexcept { return matRotation; }
		XMMATRIX GetMatWorld() noexcept { return matWorld; }

		Objet3D() noexcept;
		virtual ~Objet3D() {
			DXRelacher(pVertexBuffer);
			DXRelacher(pIndexBuffer);
			DXRelacher(pConstantBuffer);
			DXRelacher(pVertexLayout);
			DXRelacher(pSampleState);
		}

		virtual void Anime(float tempsEcoule) noexcept {};
		virtual void InitEffet();
		// Pas de noexcept sur ces implémentations vides : les redéfinitions peuvent lever
		virtual void Draw() {};
		virtual void DrawShadowMap(STypeLight::Enum typeLight) {};
		virtual void SetTexture(Texture* pTexture) noexcept {};

		BoundingBox* GetBoundingBox() noexcept { return AABBWorld.get(); }
		void SetBoundingBox(std::unique_ptr<BoundingBox> _AABB) noexcept { AABB = std::move(_AABB); }
		void SetBoundingBoxWorld(std::unique_ptr<BoundingBox> _AABB) noexcept { AABBWorld = std::move(_AABB); }

		void InitBoundingBox(size_t nbrSommets);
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

		// Pas de noexcept sur Ajouter*/UpdateBuffers vides : les redéfinitions allouent ou appellent D3D
		virtual size_t AjouterSpriteTexte(ID3D11ShaderResourceView* pTexture, int _x, int _y) { return 0; }
		virtual size_t AjouterSprite(std::string NomTexture, int _x, int _y, int _dx = 0, int _dy = 0) { return 0; }
		virtual size_t AjouterPanneau(const std::string& NomTexture, const XMFLOAT3& _position,
			float _dx = 0.0f, float _dy = 0.0f) { return 0; }
		virtual void ClearSprites() noexcept {};
		virtual void Hide(size_t key) noexcept {}
		virtual void Show(size_t key) noexcept {}
		virtual void Move(size_t key, float newX, float newY) noexcept {}
		virtual void Rotate(size_t key, float angle) noexcept {}
		virtual void UpdateBuffers(ParticleType* m_particleList, int m_currentParticleCount, float m_particleSize) {}
		virtual void Update(size_t key, float val) noexcept {}
	};
} // namespace PM3D