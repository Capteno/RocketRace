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
		// Indices d'un sommet de face (position/texture/normale)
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

		// Matériau lu dans le fichier MTL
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

			~OBJMaterial()
			{
				textureFileName = std::string();
				materialName = std::string();
			}
		};

		// Chemins
		std::string modelPath;
		std::string sourcePath;

		// Sommets
		std::vector<DirectX::XMFLOAT3> positions;	// v
		std::vector<DirectX::XMFLOAT2> texCoords;	// vt
		std::vector<DirectX::XMFLOAT3> normals;		// vn

		std::vector<OBJVertexInfo> vertices;		// Sommets par index (v/vt/vn)
		std::vector<int> indices;					// Index des triangles

		// Sous-objets
		std::vector<int> subsetIndex;				// Premier index de chaque sous-objet
		int subsetCount = 0;

		// Indicateurs
		bool hasTexCoords = false;
		bool hasNormals = false;
		bool isCullingInverted = false;
		bool isLeftHanded = false;

		// Matériaux déclarés dans le fichier OBJ
		std::string objMaterialLib;					// Nom de la bibliothèque de matériaux
		int materialCount = 0;
		std::vector<std::string> materialName;

		// Matériaux lus dans le fichier MTL
		std::vector<OBJMaterial> material;

		// Lecture des fichiers OBJ et MTL
		bool ReadOBJFile(const std::string& fileName);
		bool ReadMaterialFile();
		void ProcessOBJLine(const std::string& str);
		void ProcessMATLine(const std::string& str);

		// Cache binaire
		void SaveToBinary(const std::filesystem::path& binFilePath) const;
		bool LoadFromBinary(const std::filesystem::path& binFilePath);

	public:
		// ===== Cycle de vie =====
		~OBJLoader()
		{
			material.clear();
		}

		void Load(const LoadParams& param, bool isPhysX = false) override;

		// ===== Sommets et index =====
		size_t GetVertexCount() const noexcept override { return vertices.size(); }
		size_t GetIndexCount() const noexcept override { return indices.size(); }
		const void* GetIndexData() const noexcept override { return indices.data(); }

		const DirectX::XMFLOAT3& GetPosition(size_t vertexIndex) const noexcept override { return positions[vertices[vertexIndex].positionIndex]; }
		const DirectX::XMFLOAT2& GetTexCoord(size_t vertexIndex) const noexcept override { return texCoords[vertices[vertexIndex].texCoordIndex]; }
		const DirectX::XMFLOAT3& GetNormal(size_t vertexIndex) const noexcept override { return normals[vertices[vertexIndex].normalIndex]; }

		// ===== Sous-objets et matériaux =====
		int GetSubsetCount() const noexcept override { return subsetCount; }
		void CopySubsetIndex(std::vector<int>& dest) const override { dest = subsetIndex; }

		size_t GetMaterialCount() const noexcept override { return material.size(); }
		const std::string& GetMaterialName(int i) const noexcept override { return materialName[i]; };

		void GetMaterial(int index,
			std::string& outTextureFileName,
			std::string& outMaterialName,
			DirectX::XMFLOAT4& outAmbient,
			DirectX::XMFLOAT4& outDiffuse,
			DirectX::XMFLOAT4& outSpecular,
			float& outPower) const override;

		// ===== Accesseurs =====
		const std::string& GetSourcePath() const override { return sourcePath; }
	};
} // namespace RocketRace
