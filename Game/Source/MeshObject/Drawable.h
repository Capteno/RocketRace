#pragma once 
#include "Device/DeviceD3D11.h"
#include "GameObject/Transform.h"
#include "Light/LightId.h"
#include "MeshObject/Mesh.h"

#include <d3dx11effect.h>

namespace RocketRace
{
	class Texture;
	// Base de tout ce qui se dessine : transformation, boîte englobante, shader et Draw().
	// Le Mesh (géométrie GPU partagée) est seulement référencé.
	class Drawable {
	protected:
		Transform transform;
		BoundingBox aabbWorld = BoundingBox();

		DeviceD3D11* device = nullptr;

		const Mesh* mesh = nullptr;

		// Pour les effets et shaders
		ComPtr<ID3D11Buffer> constantBuffer;

		// Shader
		ID3DX11Effect* effect = nullptr;
		ID3DX11EffectTechnique* technique = nullptr;
		ID3DX11EffectPass* pass = nullptr;
		ID3D11InputLayout* vertexLayout = nullptr;

	public:
		Drawable() noexcept;
		virtual ~Drawable() = default;

		virtual void Draw() = 0;
		virtual void DrawShadowMap(LightId /*lightId*/) {}	// Seuls les maillages qui projettent une ombre la redéfinissent

		const BoundingBox& GetBoundingBox() noexcept { return aabbWorld; }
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