#pragma once 
#include "Light/LightId.h"
#include "MeshObject/Object3D.h"
#include "Render/Texture/Texture.h"

namespace RocketRace
{
	// Classe : Box
	// BUT : Classe de bloc 
	class Box : public Object3D {
	private:
		ID3D11ShaderResourceView* pTextureD3D = nullptr;

	public:
		Box(const float dx, const float dy, const float dz);
		virtual ~Box() override;

		void Draw() override;
		void DrawShadowMap(LightId lightId) override;

		void SetTexture(Texture* pTexture) noexcept;
	};

}
