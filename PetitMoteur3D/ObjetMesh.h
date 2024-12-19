#pragma once
#include "objet3d.h"
#include "./Dispositif/DispositifD3D11.h"
#include "d3dx11effect.h"
#include "Texture.h"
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
		void DrawShadowMap(STypeLight::Enum typeLight);

		void Anime(float tempsEcoule);

		void SetMask(Texture* _pMask) {
			pMask = _pMask->GetD3DTexture();
		}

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

		void TransfertObjet(const IChargeur& chargeur);

		ID3D11ShaderResourceView* pMask = nullptr;

		// **** Données membres
		// Les sous-objets
		int NombreSubmesh; // Nombre de sous-objets dans le mesh
		std::vector<int> SubsetIndex; // Index des sous-objets
		std::vector<int> SubsetMaterialIndex; // Index des matériaux
		std::vector<CMaterial> Material; // Vecteur des matériaux
	};
}