#pragma once 
#include "MeshObject/Object3D.h"
#include "Render/Texture/Texture.h"

namespace RocketRace
{
	class Skybox : public Object3D {
	private:
		void InitEffect();

		ID3D11ShaderResourceView* textureD3DSun = nullptr;
		ID3D11ShaderResourceView* textureD3DMoon = nullptr;

		ID3DX11EffectConstantBuffer* paramsVariable = nullptr;
		ID3DX11EffectShaderResourceVariable* textureVariable = nullptr;
		ID3DX11EffectSamplerVariable* samplerVariable = nullptr;

		struct ShadersParams
		{
			DirectX::XMMATRIX viewProj; // matrice de vue-projection
		};

	public:
		Skybox();
		virtual ~Skybox() override;

		void Draw() override;

		void SetTexture(Texture* texture, Texture* texture2) noexcept;
	};
}