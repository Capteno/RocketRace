#pragma once 
#include "MeshObject/Objet3D.h"
#include "Render/Texture/Texture.h"

namespace PM3D
{
	class Skybox : public Objet3D {
	private:
		void InitEffet();

		ID3D11ShaderResourceView* pTextureD3DSun = nullptr;
		ID3D11ShaderResourceView* pTextureD3DMoon = nullptr;

		struct ShadersParams
		{
			DirectX::XMMATRIX viewProj; // matrice de vue-projection
		};

	public:
		Skybox(const float dx, const float dy, const float dz);
		virtual ~Skybox() override;

		void Draw() override;

		void SetTexture(Texture* pTexture, Texture* pTexture2) noexcept;
	};
}