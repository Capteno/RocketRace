#pragma once

#include "Resources/Loader.h"

#include <filesystem>
#include <string>
#include <vector>

namespace RocketRace
{
	class OBJLoader : public ILoader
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
			std::string TextureFileName;
			std::string MaterialName;

			DirectX::XMFLOAT4 Ambient;
			DirectX::XMFLOAT4 Diffuse;
			DirectX::XMFLOAT4 Specular;
			float Power;
			bool Transparent;

			OBJMaterial() noexcept
				: Ambient(DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f))
				, Diffuse(DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f))
				, Specular(DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f))
				, Power(1.0f)
				, Transparent(false)
			{
			}
			~OBJMaterial() {
				TextureFileName = std::string();
				MaterialName = std::string();
			}
		};

	public:

		~OBJLoader() {
			material.clear();
		}
		void Load(const LoadParams& param, bool isPhysX = false ) override;

		size_t GetVertexCount() const noexcept override { return tabVertexInfo.size(); }
		size_t GetIndexCount() const noexcept override { return tabIndex.size(); }
		const void* GetIndexData() const noexcept override { return tabIndex.data(); }
		int GetSubsetCount() const noexcept override { return SubsetCount; }
		size_t GetMaterialCount() const noexcept override { return material.size(); }
		void GetMaterial(int _i,
			std::string& _TextureFileName,
			std::string& _MaterialName,
			DirectX::XMFLOAT4& _Ambient,
			DirectX::XMFLOAT4& _Diffuse,
			DirectX::XMFLOAT4& _Specular,
			float& _Power) const override;

		const std::string& GetMaterialName(int i) const noexcept override { return materialName[i]; };

		void CopySubsetIndex(std::vector<int>& dest) const override { dest = SubsetIndex; }

		const DirectX::XMFLOAT3& GetPosition(size_t vertexIndex) const noexcept override { return Position[tabVertexInfo[vertexIndex].PositionIndex]; }
		const DirectX::XMFLOAT2& GetTexCoord(size_t vertexIndex) const noexcept override { return TexCoord[tabVertexInfo[vertexIndex].TextCoordIndex]; }
		const DirectX::XMFLOAT3& GetNormal(size_t vertexIndex) const noexcept override { return Normals[tabVertexInfo[vertexIndex].NormalIndex]; }

		void SaveToBinary(const std::filesystem::path& binFilePath) const;
		bool LoadFromBinary(const std::filesystem::path& binFilePath);

		const std::string& GetSourcePath() const override { return sourcePath; }

	private:
		// FONCTIONS
		bool ReadOBJFile(const std::string& fileName);
		bool ReadMaterialFile();
		void ProcessOBJLine(const std::string& str);
		void ProcessMATLine(const std::string& str);
		int FindVertex(const OBJVertexInfo& vertex) noexcept;

		std::string modelPath;
		std::string sourcePath;

		// *** Les sommets 
		std::vector<DirectX::XMFLOAT3> Position;				// Tableau des positions ( v )
		std::vector<DirectX::XMFLOAT2> TexCoord;				// Tableau des coordonnées de texture ( vt )
		std::vector<DirectX::XMFLOAT3> Normals;				// Tableau des normales ( vn )

		std::vector<OBJVertexInfo> tabVertexInfo;	// Sommets par index  no/no/no
		std::vector<int> tabIndex;					// Index pour les polygones (triangles)

		// *** Les sous-objets
		std::vector<int> SubsetIndex;			// index
		int SubsetCount = 0;					// nombre de sous objets

		// *** Indicateurs
		bool bTexCoord = false;   // Il y a des coordonnées de texture
		bool bNormals = false;	  // Il y a des normales
		bool bInvertCulling = false;
		bool bLeftHanded = false;

		// *** Materiaux - Dans le fichier OBJ
		std::string OBJMaterialLib;			// Nom de la bibliotheque materiaux
		int MaterialCount = 0;			// Nombre de materiaux
		std::vector<std::string> materialName;	// Nom des materiaux

		// *** Materiaux - Dans le fichier MTL
		std::vector<OBJMaterial> material;
	};
} // namespace RocketRace
