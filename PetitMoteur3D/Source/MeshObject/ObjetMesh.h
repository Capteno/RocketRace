#pragma once
#include "Light/TypeLight.h"
#include "MeshObject/Objet3D.h"
#include "Ressource/Chargeur.h"

#include <string>
#include <vector>
namespace PM3D
{
	class ObjetMesh : public Objet3D
	{
	public:
		ObjetMesh() = default;
		ObjetMesh(const IChargeur& chargeur);
		~ObjetMesh() override;

		void Draw() override;
		void DrawShadowMap(STypeLight::Enum typeLight) override;

	protected:
		
		class CMaterial
		{
		public:
			std::string NomFichierTexture;
			std::string NomMateriau;

			ID3D11ShaderResourceView* pTextureD3D;

			DirectX::XMFLOAT4 Ambient;
			DirectX::XMFLOAT4 Diffuse;
			DirectX::XMFLOAT4 Specular;
			float Puissance;
			bool transparent;
			CMaterial() noexcept
			{
				Ambient = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
				Diffuse = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
				Specular = DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
				transparent = false;
				Puissance = 4;
				pTextureD3D = NULL;
			}
		};

		void TransfertObjet(const IChargeur& chargeur);

		// **** Données membres
		// Les sous-objets
		int NombreSubmesh = 0; // Nombre de sous-objets dans le mesh
		std::vector<int> SubsetIndex; // Index des sous-objets
		std::vector<int> SubsetMaterialIndex; // Index des matériaux
		std::vector<CMaterial> Material; // Vecteur des matériaux
	};
}