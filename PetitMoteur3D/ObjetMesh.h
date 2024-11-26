#pragma once
#include "objet3d.h"
#include "./Dispositif/DispositifD3D11.h"
#include "d3dx11effect.h"
#include "chargeur.h"
#include <vector>
namespace PM3D
{


	class ObjetMesh : public Objet3D
	{
	public:
		ObjetMesh() = default;
		ObjetMesh(const IChargeur& chargeur);
		~ObjetMesh() override;

		void Draw();
		void DrawShadowMap();
		void DrawMiniMap();

		void InitEffet();

		void Anime(float tempsEcoule);

	protected:
		
		class CMaterial
		{
		public:
			std::string NomFichierTexture;
			std::string NomMateriau;
			ID3D11ShaderResourceView* pTextureD3D;
			XMFLOAT4 Ambient;
			XMFLOAT4 Diffuse;
			XMFLOAT4 Specular;
			float Puissance;
			bool transparent;
			CMaterial()
			{
				Ambient = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
				Diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
				Specular = XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
				transparent = false;
				Puissance = 4;
				pTextureD3D = NULL;
				NomFichierTexture = "";
			}
			~CMaterial()
			{
				//DXRelacher(pTextureD3D);
			}
		};

		struct ShadersParams // toujours un multiple de 16 pour les constantes
		{
			XMMATRIX matWorldViewProj; // la matrice totale
			XMMATRIX matLightWorldViewProj; // la matrice totale
			XMMATRIX matWorld; // matrice de transformation dans le monde
			XMVECTOR vLumiere; // la position de la source d’éclairage (Point)
			XMVECTOR vCamera; // la position de la caméra
			XMVECTOR vAEcl; // la valeur ambiante de l’éclairage
			XMVECTOR vAMat; // la valeur ambiante du matériau
			XMVECTOR vDEcl; // la valeur diffuse de l’éclairage
			XMVECTOR vDMat; // la valeur diffuse du matériau
			XMVECTOR vSEcl; // la valeur spéculaire de l’éclairage
			XMVECTOR vSMat; // la valeur spéculaire du matériau
			float puissance; // la puissance de spécularité
			int bTex; // Texture ou materiau
			XMFLOAT2 remplissage; // Ne sert à rien, garanti le multiple de 16
		};

		struct ShadowMapShadersParams // toujours un multiple de 16 pour les constantes
		{
			XMMATRIX matLightWorldViewProj; // la matrice totale
		};

		void TransfertObjet(const IChargeur& chargeur);

		// **** Données membres
		// Les sous-objets
		int NombreSubmesh; // Nombre de sous-objets dans le mesh
		std::vector<int> SubsetIndex; // Index des sous-objets
		std::vector<int> SubsetMaterialIndex; // Index des matériaux
		std::vector<CMaterial> Material; // Vecteur des matériaux
	};
}