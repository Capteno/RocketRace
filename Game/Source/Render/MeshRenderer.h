#pragma once

#include "Light/LightId.h"
#include "Light/LightParams.h"
#include "Render/Mesh.h"
#include "Utils/Singleton.h"

#include <d3dx11effect.h>
#include <DirectXMath.h>

namespace RocketRace
{
	class MeshRenderer : public Singleton<MeshRenderer>
	{
	public:
		// Taille toujours multiple de 16 octets (contrainte des constant buffers)
		struct ShadersParams
		{
			DirectX::XMMATRIX matWorldViewProj{};	// matrice totale
			DirectX::XMMATRIX matWorld{};			// matrice de transformation dans le monde

			DirectX::XMVECTOR vCamera{};			// position de la caméra

			LightParams lights[lightCount];			// paramètres des lumières

			DirectX::XMVECTOR vAMat{};				// valeur ambiante du matériau
			DirectX::XMVECTOR vDMat{};				// valeur diffuse du matériau
			DirectX::XMVECTOR vSMat{};				// valeur spéculaire du matériau

			float power = 0.0f;						// puissance de spécularité
			float hasTexture = 0.0f;				// 1 si texture, 0 si matériau seul
			DirectX::XMFLOAT2 padding{};			// complète au multiple de 16
		};

	private:
		struct ShadowMapShadersParams { DirectX::XMMATRIX matLightWorldViewProj; };

		// Rendu : effet "Phong"
		ID3DX11Effect* effect = nullptr;
		ID3DX11EffectPass* pass = nullptr;
		ID3D11InputLayout* vertexLayout = nullptr;
		ComPtr<ID3D11Buffer> constantBuffer;
		ID3DX11EffectConstantBuffer* paramsVariable = nullptr;
		ID3DX11EffectShaderResourceVariable* textureVariable = nullptr;
		ID3DX11EffectShaderResourceVariable* shadowMapsVariable = nullptr;
		ID3DX11EffectSamplerVariable* samplerVariable = nullptr;

		// Ombres : effet "ShadowMap", passes 0/1/2 = normal/spot/proj
		ID3DX11Effect* effectSM = nullptr;
		ID3DX11EffectPass* passSM = nullptr;
		ID3DX11EffectPass* passSMSpot = nullptr;
		ID3DX11EffectPass* passSMProj = nullptr;
		ID3D11InputLayout* vertexLayoutSM = nullptr;
		ComPtr<ID3D11Buffer> constantBufferSM;
		ID3DX11EffectConstantBuffer* paramsVariableSM = nullptr;
		ID3DX11EffectShaderResourceVariable* textureVariableSM = nullptr;

		void Bind(const Mesh& mesh, ID3D11InputLayout* layout);   // topologie, layout, IB (mesh.format), VB
		void DrawRange(const Mesh& mesh, size_t first, size_t last, DirectX::FXMMATRIX world);
		void DrawShadowRange(const Mesh& mesh, size_t first, size_t last, DirectX::FXMMATRIX world, LightId lightId);

	public:
		// ===== Cycle de vie =====
		void Init();   // après la création du device

		// ===== Rendu =====
		void Draw(const Mesh& mesh, DirectX::FXMMATRIX world);
		void DrawSubmesh(const Mesh& mesh, size_t i, DirectX::FXMMATRIX world);

		// ===== Ombres =====
		void DrawShadow(const Mesh& mesh, DirectX::FXMMATRIX world, LightId lightId);
		void DrawSubmeshShadow(const Mesh& mesh, size_t i, DirectX::FXMMATRIX world, LightId lightId);
	};
}
