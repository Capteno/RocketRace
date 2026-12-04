#pragma once 
#include "MeshObject/Objet3D.h"
#include "Render/Texture/Texture.h"

namespace PM3D
{
	// Classe : Box
	// BUT : Classe de bloc 
	class StormMesh : public Objet3D {
	private:
		void InitEffet();

		ID3D11ShaderResourceView* pTextureD3D = nullptr;

	public:
		StormMesh(const float dx, const float dy, const float dz);
		virtual ~StormMesh() override;
		
		void Draw() override;

		void SetTexture(Texture* pTexture) noexcept;
	};

}