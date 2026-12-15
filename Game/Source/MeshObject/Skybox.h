#pragma once

#include "MeshObject/Drawable.h"
#include "Render/Texture/Texture.h"

namespace RocketRace
{
	class Skybox : public Drawable
	{
	private:
		struct ShadersParams
		{
			DirectX::XMMATRIX viewProj; // Matrice de vue-projection
		};

		// Textures du ciel selon le biome
		ID3D11ShaderResourceView* textureD3DSun = nullptr;
		ID3D11ShaderResourceView* textureD3DMoon = nullptr;

		// Variables de l'effet
		ID3DX11EffectConstantBuffer* paramsVariable = nullptr;
		ID3DX11EffectShaderResourceVariable* textureVariable = nullptr;
		ID3DX11EffectSamplerVariable* samplerVariable = nullptr;

		void InitEffect();

	public:
		// ===== Cycle de vie =====
		Skybox();
		virtual ~Skybox() override;

		// ===== Rendu =====
		void Draw() override;
		void SetTexture(Texture* texture, Texture* texture2) noexcept;
	};
} // namespace RocketRace
