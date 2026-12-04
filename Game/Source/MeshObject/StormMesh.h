#pragma once 
#include "MeshObject/Object3D.h"
#include "Render/Texture/Texture.h"

namespace RocketRace
{
	// Classe : Box
	// BUT : Classe de bloc 
	class StormMesh : public Object3D {
	private:
		void InitEffect();

		ID3D11ShaderResourceView* pTextureD3D = nullptr;

	public:
		StormMesh(const float dx, const float dy, const float dz);
		virtual ~StormMesh() override;
		
		void Draw() override;

		void SetTexture(Texture* pTexture) noexcept;
	};

}