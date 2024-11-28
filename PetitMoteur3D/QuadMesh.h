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
	class QuadMesh : public Objet3D {
	private:

		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			XMFLOAT2	remplissage;			// Ne sert à rien, garanti le multiple de 16
		};

		Sommet* sommets;
		uint16_t* index_bloc;

	public:
		QuadMesh();
		virtual ~QuadMesh() override;

		void InitEffet() override;

		void Draw() override;
	};

}
