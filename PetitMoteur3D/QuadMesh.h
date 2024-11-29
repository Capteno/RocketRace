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
		Sommet* sommets;
		uint16_t* index_bloc;

	protected:
		struct PostFXParams // toujours un multiple de 16 pour les constantes
		{
			XMFLOAT4	remplissage;			// Ne sert à rien, garanti le multiple de 16
		};

	public:
		QuadMesh();
		virtual ~QuadMesh();

		virtual void InitEffet();

		virtual void Draw();
	};

}
