#pragma once
#include "Light/TypeLight.h"
#include "MeshObject/Object3D.h"
#include "Resources/Loader.h"

#include <string>
#include <vector>
namespace RocketRace
{
	class MeshObject : public Object3D
	{
	public:
		MeshObject() = default;
		MeshObject(const ILoader& loader);
		~MeshObject() override;

		void Draw() override;
		void DrawShadowMap(STypeLight::Enum typeLight) override;

	protected:
		
		class CMaterial
		{
		public:
			std::string TextureFileName;
			std::string MaterialName;

			ID3D11ShaderResourceView* pTextureD3D;

			DirectX::XMFLOAT4 Ambient;
			DirectX::XMFLOAT4 Diffuse;
			DirectX::XMFLOAT4 Specular;
			float Power;
			bool transparent;
			CMaterial() noexcept
			{
				Ambient = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
				Diffuse = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
				Specular = DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
				transparent = false;
				Power = 4;
				pTextureD3D = NULL;
			}
		};

		void TransferObject(const ILoader& loader);

		// **** Données membres
		// Les sous-objets
		int SubmeshCount = 0; // Nombre de sous-objets dans le mesh
		std::vector<int> SubsetIndex; // Index des sous-objets
		std::vector<int> SubsetMaterialIndex; // Index des matériaux
		std::vector<CMaterial> Material; // Vecteur des matériaux
	};
}