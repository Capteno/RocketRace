#pragma once 
#include "MeshObject/Objet3D.h" 
#include "Dispositif/DispositifD3D11.h"
#include "d3dx11effect.h" 
#include "Render/Texture/Texture.h" 
#include "MeshObject/Sommet.h" 

#include <memory>

namespace PM3D
{
	class Skybox : public Objet3D {
	private:
		void InitEffet();

		ID3D11ShaderResourceView* pTextureD3DSun = nullptr;
		ID3D11ShaderResourceView* pTextureD3DMoon = nullptr;

		Sommet* sommets;
		uint16_t* index_bloc;

		struct ShadersParams
		{
			XMMATRIX viewProj; // matrice de vue-projection
		};

	public:
		Skybox(const float dx, const float dy, const float dz);
		virtual ~Skybox() override;

		virtual void Anime(float tempsEcoule) noexcept;

		void Draw();

		void SetTexture(Texture* pTexture, Texture* pTexture2) noexcept;
	};
}