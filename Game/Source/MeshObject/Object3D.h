#pragma once 
#include "Device/DeviceD3D11.h"
#include "GameObject/Transform.h"
#include "Light/LightId.h"
#include "MeshObject/Mesh.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	class Texture;
	// Classe : CObjet3D 
	// 
	// BUT : Classe de base de tous nos objets 3D 
	// 
	class Object3D {
	protected:
		Transform transform;
		BoundingBox AABBWorld = BoundingBox();

		DeviceD3D11* pDevice = nullptr;

		const Mesh* mesh = nullptr;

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

		void UpdateMatScaling(DirectX::XMMATRIX newMatScaling) {
			transform.SetScaling(newMatScaling);
			UpdateBoundingBoxWorld();
		}

		void UpdateMatRotation(DirectX::XMMATRIX newMatRotation) {
			transform.SetRotation(newMatRotation);
			UpdateBoundingBoxWorld();
		}

		void UpdateMatTranslation(DirectX::XMMATRIX newMatTranslation) {
			transform.SetTranslation(newMatTranslation);
			UpdateBoundingBoxWorld();
		}

		void UpdateMatRotationTranslation(DirectX::FXMMATRIX r, DirectX::CXMMATRIX t) {
			transform.SetRotationTranslation(r, t);
			UpdateBoundingBoxWorld();
		}
	};
} // namespace RocketRace