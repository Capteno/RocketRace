#pragma once 
#include "MeshObject/Object3D.h"
#include "Render/Texture/Texture.h"

namespace RocketRace
{
	// Classe : Box
	// BUT : Classe de bloc 
	class StormMesh : public Object3D {
	private:
		ID3D11ShaderResourceView* stormTexture = nullptr;
		ID3DX11EffectConstantBuffer* paramsVariable = nullptr;
		ID3DX11EffectShaderResourceVariable* textureVariable = nullptr;

		struct StormParams
		{
			DirectX::XMMATRIX	matWorldViewProj{};
		};

	public:
		StormMesh(const float dx, const float dy, const float dz);
		virtual ~StormMesh() override = default;
		
		void Draw() override;

		void SetTexture(Texture* texture) noexcept
		{
			stormTexture = texture->GetD3DTexture();
		}
	};
}