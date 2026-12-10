#pragma once

#include "Resources/ILoader.h"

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
				: positionIndex()
				, texCoordIndex()
				, normalIndex()
			{ }

			int positionIndex;
			int texCoordIndex;
			int normalIndex;
		};

		class OBJMaterial
		{
		public:
			std::string textureFileName;
			std::string materialName;

			DirectX::XMFLOAT4 ambient;
			DirectX::XMFLOAT4 diffuse;
			DirectX::XMFLOAT4 specular;
			float power;
			bool isTransparent;

			OBJMaterial() noexcept
				: ambient(DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f))
				, diffuse(DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f))
				, specular(DirectX::XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f))
				, power(1.0f)
				, isTransparent(false)
			{
			}
			~OBJMaterial() {
				textureFileName = std::string();
				materialName = std::string();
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
		int GetSubsetCount() const noexcept override { return subsetCount; }
		size_t GetMaterialCount() const noexcept override { return material.size(); }
		void GetMaterial(int index,
			std::string& outTextureFileName,
			std::string& outMaterialName,
			DirectX::XMFLOAT4& outAmbient,
			DirectX::XMFLOAT4& outDiffuse,
			DirectX::XMFLOAT4& outSpecular,
			float& outPower) const override;

		const std::string& GetMaterialName(int i) const noexcept override { return materialName[i]; };

		void CopySubsetIndex(std::vector<int>& dest) const override { dest = subsetIndex; }

		const DirectX::XMFLOAT3& GetPosition(size_t vertexIndex) const noexcept override { return positions[tabVertexInfo[vertexIndex].positionIndex]; }
		const DirectX::XMFLOAT2& GetTexCoord(size_t vertexIndex) const noexcept override { return texCoords[tabVertexInfo[vertexIndex].texCoordIndex]; }
		const DirectX::XMFLOAT3& GetNormal(size_t vertexIndex) const noexcept override { return normals[tabVertexInfo[vertexIndex].normalIndex]; }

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
		std::vector<DirectX::XMFLOAT3> positions;				// Tableau des positions ( v )
		std::vector<DirectX::XMFLOAT2> texCoords;				// Tableau des coordonnées de texture ( vt )
		std::vector<DirectX::XMFLOAT3> normals;				// Tableau des normales ( vn )

		std::vector<OBJVertexInfo> tabVertexInfo;	// Sommets par index  no/no/no
		std::vector<int> tabIndex;					// Index pour les polygones (triangles)

		// *** Les sous-objets
		std::vector<int> subsetIndex;			// index
		int subsetCount = 0;					// nombre de sous objets

		// *** Indicateurs
		bool hasTexCoords = false;   // Il y a des coordonnées de texture
		bool hasNormals = false;	  // Il y a des normales
		bool isCullingInverted = false;
		bool isLeftHanded = false;

		// *** Materiaux - Dans le fichier OBJ
		std::string objMaterialLib;			// Nom de la bibliotheque materiaux
		int materialCount = 0;			// Nombre de materiaux
		std::vector<std::string> materialName;	// Nom des materiaux

		// *** Materiaux - Dans le fichier MTL
		std::vector<OBJMaterial> material;
	};
} // namespace RocketRace
