#pragma once 
#include "Device/DeviceD3D11.h"
#include "Light/LightParams.h"
#include "Light/TypeLight.h"
#include "MeshObject/Vertex.h"
#include "Utils/Constants.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <memory>
#include <vector>

namespace RocketRace
{
	struct BoundingBox {
		float xMin, xMax, yMin, yMax, zMin, zMax;
	};

	class Texture;
	// Classe : CObjet3D 
	// 
	// BUT : Classe de base de tous nos objets 3D 
	// 
	class Object3D {
	protected:
		DirectX::XMMATRIX matWorld = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX matScaling = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX matRotation = DirectX::XMMatrixIdentity();
		DirectX::XMMATRIX matTranslation = DirectX::XMMatrixIdentity();

		std::unique_ptr <BoundingBox> AABB;
		std::unique_ptr <BoundingBox> AABBWorld;

		std::vector<Vertex> vertices;
		size_t nbVertices = 0;

		ComPtr<ID3D11SamplerState> pSampleState;
		DeviceD3D11* pDevice = nullptr;

		// Pour l'objet 3D
		ComPtr<ID3D11Buffer> pVertexBuffer;
		ComPtr<ID3D11Buffer> pIndexBuffer;

		// Pour les effets et shaders
		ComPtr<ID3D11Buffer> pConstantBuffer;
		ComPtr<ID3D11InputLayout> pVertexLayout;

		// Pour les ombres
		ID3DX11Effect* pEffect = nullptr;
		ID3DX11EffectTechnique* pTechnique = nullptr;
		ID3DX11EffectPass* pPass = nullptr;

		// Pour les ombres
		ID3DX11Effect* pEffectSM = nullptr;
		ID3DX11EffectTechnique* pTechniqueSM = nullptr;
		ID3DX11EffectPass* pPassSM = nullptr;
		ID3DX11EffectPass* pPassSMSpot = nullptr;
		ID3DX11EffectPass* pPassSMProj = nullptr;

		struct ShadersParams // toujours un multiple de 16 pour les constantes
		{
			DirectX::XMMATRIX	matWorldViewProj{};		// la matrice totale
			DirectX::XMMATRIX	matWorld{};				// matrice de transformation dans le monde
			
			DirectX::XMVECTOR	vCamera{};				// la position de la caméra

			LightParams lights[NB_LIGHTS];		// les paramètres des lumières

			DirectX::XMVECTOR	vAMat{};				// la valeur ambiante du matériau
			DirectX::XMVECTOR	vDMat{};				// la valeur diffuse du matériau
			DirectX::XMVECTOR	vSMat{};				// la valeur spéculaire du matériau

			float		power = 0.0f;		// la puissance de spécularité
			float		bTex = 0.0f;			// Texture ou materiau
			DirectX::XMFLOAT2	padding{};			// Ne sert à rien, garanti le multiple de 16
		};

		struct ShadowMapShadersParams
		{
			DirectX::XMMATRIX	matLightWorldViewProj;	// la matrice totale
		};

		// Détache la texture du shader avant de réutiliser la ressource comme cible de rendu (shadow map, post-process).
		// Même effet que SetResource(nullptr), mais l'annotation SAL de SetResource refuse nullptr alors que celle de SetResourceArray l'accepte.
		static void DetachTexture(ID3DX11EffectShaderResourceVariable* variable)
		{
			ID3D11ShaderResourceView* none = nullptr;
			variable->SetResourceArray(&none, 0, 1);
		}

	public:

		DirectX::XMMATRIX GetMatRot() noexcept { return matRotation; }
		DirectX::XMMATRIX GetMatWorld() noexcept { return matWorld; }

		Object3D() noexcept;
		virtual ~Object3D() = default;

		virtual void InitEffect();

		virtual void Draw() = 0;
		virtual void DrawShadowMap(STypeLight::Enum /*typeLight*/) {}	// Seuls les maillages qui projettent une ombre la redéfinissent

		BoundingBox* GetBoundingBox() noexcept { return AABBWorld.get(); }
		void SetBoundingBox(std::unique_ptr<BoundingBox> _AABB) noexcept { AABB = std::move(_AABB); }
		void SetBoundingBoxWorld(std::unique_ptr<BoundingBox> _AABB) noexcept { AABBWorld = std::move(_AABB); }

		void InitBoundingBox(size_t nbrVertices);
		void UpdateBoundingBoxWorld();

		void UpdateMatWorld() {
			matWorld = matScaling * matRotation * matTranslation;
			UpdateBoundingBoxWorld();
		}

		void UpdateMatScaling(DirectX::XMMATRIX newMatScaling) {
			matScaling = newMatScaling;
			UpdateMatWorld();
		}

		void UpdateMatRotation(DirectX::XMMATRIX newMatRotation) {
			matRotation = newMatRotation;
			UpdateMatWorld();
		}

		void UpdateMatTranslation(DirectX::XMMATRIX newMatTranslation) {
			matTranslation = newMatTranslation;
			UpdateMatWorld();
		}

		void CreateSamplerState();
	};
} // namespace RocketRace