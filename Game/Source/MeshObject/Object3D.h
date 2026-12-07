#pragma once 
#include "Device/DeviceD3D11.h"
#include "Light/LightParams.h"
#include "Light/LightId.h"
#include "MeshObject/Vertex.h"
#include "MeshObject/Mesh.h"
#include "Resources/resource.h"
#include "Utils/Constants.h"
#include "Utils/DXCreate.h"

#include <d3dx11effect.h>

#include <memory>
#include <vector>

namespace RocketRace
{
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

		BoundingBox AABBWorld = BoundingBox();

		DeviceD3D11* pDevice = nullptr;

		Mesh mesh;

		// Pour les effets et shaders
		ComPtr<ID3D11Buffer> pConstantBuffer;

		// Shader
		ID3DX11Effect* pEffect = nullptr;
		ID3DX11EffectTechnique* pTechnique = nullptr;
		ID3DX11EffectPass* pPass = nullptr;
		ID3D11InputLayout* pVertexLayout = nullptr;

	public:
		Object3D() noexcept;
		virtual ~Object3D() = default;

		virtual void Draw() = 0;
		virtual void DrawShadowMap(LightId /*lightId*/) {}	// Seuls les maillages qui projettent une ombre la redéfinissent

		const BoundingBox& GetBoundingBox() noexcept { return AABBWorld; }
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
	};
} // namespace RocketRace