#pragma once 
#include "Light/TypeLight.h"
#include "MeshObject/Objet3D.h"
#include "Render/Texture/Texture.h"

namespace PM3D
{
	// Classe : Box
	// BUT : Classe de bloc 
	class Box : public Objet3D {
	private:
		ID3D11ShaderResourceView* pTextureD3D = nullptr;

	public:
		Box(const float dx, const float dy, const float dz);
		virtual ~Box() override;

		void Draw() override;
		void DrawShadowMap(STypeLight::Enum typeLight) override;

		void SetTexture(Texture* pTexture) noexcept;
	};

}
