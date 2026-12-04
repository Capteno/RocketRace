#pragma once

#include "Ressource/Chargeur.h"

#include <string>
#include <vector>

namespace PM3D
{
	class ChargeurOBJ : public IChargeur
	{
	private:
		class OBJVertexInfo
		{
		public:
			OBJVertexInfo() noexcept
				: PositionIndex()
				, TextCoordIndex()
				, NormalIndex()
			{ }

			int PositionIndex;
			int TextCoordIndex;
			int NormalIndex;
		};

		class OBJMaterial
		{
		public:
			std::string NomFichierTexture;
			std::string NomMateriau;

			DirectX::XMFLOAT4 Ambient;
			DirectX::XMFLOAT4 Diffuse;
			DirectX::XMFLOAT4 Specular;
			float Puissance;
			bool Transparent;

			OBJMaterial() noexcept
				: Ambient(DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f))
				, Diffuse(DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f))
				, Specular(DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f))
				, Puissance(1.0f)
				, Transparent(false)
			{
			}
			~OBJMaterial() {
				NomFichierTexture = std::string();
				NomMateriau = std::string();
			}
		};

	public:

		~ChargeurOBJ() {
			material.clear();
		}
		void Chargement(const ParametresChargement& param, bool isPhysX = false ) override;

		size_t GetNombreSommets() const noexcept override { return tabVertexInfo.size(); }
		size_t GetNombreIndex() const noexcept override { return tabIndex.size(); }
		const void* GetIndexData() const noexcept override { return tabIndex.data(); }
		int GetNombreSubset() const noexcept override { return NombreSubset; }
		size_t GetNombreMaterial() const noexcept override { return material.size(); }
		void GetMaterial(int _i,
			std::string& _NomFichierTexture,
			std::string& _NomMateriau,
			DirectX::XMFLOAT4& _Ambient,
			DirectX::XMFLOAT4& _Diffuse,
			DirectX::XMFLOAT4& _Specular,
			float& _Puissance) const override;

		const std::string& GetMaterialName(int i) const noexcept override { return materialName[i]; };

		void CopieSubsetIndex(std::vector<int>& dest) const override { dest = SubsetIndex; }

		const DirectX::XMFLOAT3& GetPosition(size_t NoSommet) const noexcept override { return Position[tabVertexInfo[NoSommet].PositionIndex]; }
		const DirectX::XMFLOAT2& GetCoordTex(size_t NoSommet) const noexcept override { return CoordTex[tabVertexInfo[NoSommet].TextCoordIndex]; }
		const DirectX::XMFLOAT3& GetNormale(size_t NoSommet) const noexcept override { return Normale[tabVertexInfo[NoSommet].NormalIndex]; }

		void SaveToBinary(const std::string& binFilePath) const;
		bool LoadFromBinary(const std::string& binFilePath);

	private:
		// FONCTIONS
		bool LireFichier(const std::string& nomFichier);
		bool LireFichierMateriel();
		void TraiterLigneOBJ(const std::string& str);
		void TraiterLigneMAT(const std::string& str);
		int TrouverVertex(const OBJVertexInfo& vertex) noexcept;

		std::string cheminModele;

		// *** Les sommets 
		std::vector<DirectX::XMFLOAT3> Position;				// Tableau des positions ( v )
		std::vector<DirectX::XMFLOAT2> CoordTex;				// Tableau des coordonnées de texture ( vt )
		std::vector<DirectX::XMFLOAT3> Normale;				// Tableau des normales ( vn )

		std::vector<OBJVertexInfo> tabVertexInfo;	// Sommets par index  no/no/no
		std::vector<int> tabIndex;					// Index pour les polygones (triangles)

		// *** Les sous-objets
		std::vector<int> SubsetIndex;			// index
		int NombreSubset = 0;					// nombre de sous objets

		// *** Indicateurs
		bool bCoordTex = false;   // Il y a des coordonnées de texture
		bool bNormales = false;	  // Il y a des normales
		bool bInverserCulling = false;
		bool bMainGauche = false;

		// *** Materiaux - Dans le fichier OBJ
		std::string OBJMaterialLib;			// Nom de la bibliotheque materiaux
		int NombreMateriaux = 0;			// Nombre de materiaux
		std::vector<std::string> materialName;	// Nom des materiaux

		// *** Materiaux - Dans le fichier MTL
		std::vector<OBJMaterial> material;
	};
} // namespace PM3D
