#pragma once

#include "Light/LightId.h"
#include "Light/LightParams.h"
#include "MeshObject/Mesh.h"
#include "Utils/Singleton.h"

#include <d3dx11effect.h>
#include <DirectXMath.h>

namespace RocketRace
{
	class MeshRenderer : public Singleton<MeshRenderer>
	{
	public:
		struct ShadersParams // toujours un multiple de 16 pour les constantes
		{
			DirectX::XMMATRIX	matWorldViewProj{};	// la matrice totale
			DirectX::XMMATRIX	matWorld{};			// matrice de transformation dans le monde

			DirectX::XMVECTOR	vCamera{};			// la position de la caméra

			LightParams lights[lightCount];			// les paramètres des lumières

			DirectX::XMVECTOR	vAMat{};			// la valeur ambiante du matériau
			DirectX::XMVECTOR	vDMat{};			// la valeur diffuse du matériau
			DirectX::XMVECTOR	vSMat{};			// la valeur spéculaire du matériau

			float		power = 0.0f;				// la puissance de spécularité
			float		bTex = 0.0f;				// Texture ou materiau
			DirectX::XMFLOAT2	padding{};			// Ne sert à rien, garanti le multiple de 16
		};

		void Init();   // après la création du device

		void Draw(const Mesh& mesh, DirectX::FXMMATRIX world);
		void DrawSubmesh(const Mesh& mesh, size_t i, DirectX::FXMMATRIX world);
		void DrawShadow(const Mesh& mesh, DirectX::FXMMATRIX world, LightId lightId);
		void DrawSubmeshShadow(const Mesh& mesh, size_t i, DirectX::FXMMATRIX world, LightId lightId);

	private:
		struct ShadowMapShadersParams { DirectX::XMMATRIX matLightWorldViewProj; };

		void Bind(const Mesh& mesh, ID3D11InputLayout* layout);   // topologie, layout, IB (mesh.format), VB
		void DrawRange(const Mesh& mesh, size_t first, size_t last, DirectX::FXMMATRIX world);
		void DrawShadowRange(const Mesh& mesh, size_t first, size_t last, DirectX::FXMMATRIX world, LightId lightId);

		// Phong : "MiniPhongSMPCF"
		ID3DX11Effect* pEffect = nullptr;
		ID3DX11EffectPass* pPass = nullptr;
		ID3D11InputLayout* pVertexLayout = nullptr;
		ComPtr<ID3D11Buffer> pConstantBuffer;

		// Ombres : "ShadowMap", passes 0/1/2 = normal/spot/proj
		ID3DX11Effect * pEffectSM = nullptr;
		ID3DX11EffectPass* pPassSM = nullptr;
		ID3DX11EffectPass* pPassSMSpot = nullptr;
		ID3DX11EffectPass* pPassSMProj = nullptr;
		ID3D11InputLayout* pVertexLayoutSM = nullptr;
		ComPtr<ID3D11Buffer> pConstantBufferSM;
	};
}