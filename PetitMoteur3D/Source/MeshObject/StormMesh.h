#pragma once 
#include "MeshObject/Objet3D.h" 
#include "Dispositif/DispositifD3D11.h"
#include "d3dx11effect.h" 
#include "Render/Texture/Texture.h" 
#include "MeshObject/Sommet.h" 


namespace PM3D
{
	// Classe : Box
	// BUT : Classe de bloc 
	class StormMesh : public Objet3D {
	private:
		void InitEffet();

		ID3D11ShaderResourceView* pTextureD3D = nullptr;

		Sommet* sommets;
		uint16_t* index_bloc;

	public:
		StormMesh(const float dx, const float dy, const float dz);
		virtual ~StormMesh() override;

		virtual void Anime(float tempsEcoule) noexcept;
		
		void Draw();

		void SetTexture(Texture* pTexture) noexcept;
	};

}