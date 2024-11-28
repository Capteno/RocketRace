#pragma once 
#include "Objet3D.h" 
#include "./Dispositif/DispositifD3D11.h"
#include "d3dx11effect.h" 
#include "Texture.h" 
#include "Sommet.h" 


namespace PM3D
{
	// Classe : Box
	// BUT : Classe de bloc 
	class Box : public Objet3D {
	private:
		ID3D11ShaderResourceView* pTextureD3D = nullptr;

		Sommet* sommets;
		uint16_t* index_bloc;

	public:
		Box(const float dx, const float dy, const float dz);
		virtual ~Box() override;

		virtual void Anime(float tempsEcoule);

		void Draw();
		void DrawShadowMap(STypeLight::Enum typeLight);

		void SetTexture(Texture* pTexture);
	};

}
