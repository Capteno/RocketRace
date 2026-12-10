#include "stdafx.h"
#include "Resources/OBJLoader.h"

#include "Resources/ILoader.h"
#include "Utils/util.h"

#include <cerrno>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

using namespace DirectX;

namespace
{
	// fonctions de conversion  ref:CodeGURU
	template <class T>
	bool FromString(T& t,
		const std::string& s,
		std::ios_base& (*f)(std::ios_base&))
	{
		std::istringstream iss(s);
		return !(iss >> f >> t).fail();
	}

	template <class T>
	bool Extract(std::istringstream& iss, T& f1)
	{
		return !(iss >> std::dec >> f1).fail();
	}

	template <class T>
	bool Extract(std::istringstream& iss, T& f1, T& f2)
	{
		return !(iss >> std::dec >> f1 >> std::dec >> f2).fail();
	}

	template <class T>
	bool Extract(std::istringstream& iss, T& f1, T& f2, T& f3)
	{
		return !(iss >> std::dec >> f1 >> std::dec >> f2 >> std::dec >> f3).fail();
	}

	template <class T>
	void ExtractVertex(const std::string& s, T& f1, T& f2, T& f3, bool hasTexCoord, bool hasNormal)
	{
		std::istringstream iss(s);
		iss >> std::dec >> f1;
		if (hasTexCoord || hasNormal)
		{
			iss.get();
			if (hasTexCoord) iss >> std::dec >> f2;
			if (hasNormal)
			{
				iss.get();
				iss >> std::dec >> f3;
			}
		}
	}
}

namespace RocketRace
{

	void OBJLoader::Load(const LoadParams& param, bool isPhysX)
	{
		// On suppose que tout est au même endroit 
		modelPath = param.pathName;
		sourcePath = param.pathName + param.fileName;
		const std::filesystem::path binFilePath = CachePath(modelPath + param.fileName, "_Mesh.cache");

		if ( !isPhysX && LoadFromBinary(binFilePath)) {
			//Successfully loaded from binary
			return;
		}

		// Les indices de OBJ commencent à 1
		positions.emplace_back(0.0f, 0.0f, 0.0f);
		texCoords.emplace_back(0.0f, 0.0f);
		normals.emplace_back(0.0f, 0.0f, 0.0f);

		subsetCount = 0;
		materialCount = 0;
		hasNormals = false;
		hasTexCoords = false;
		isCullingInverted = param.isCullingInverted;
		isLeftHanded = param.isLeftHanded;

		ReadOBJFile(modelPath + param.fileName);

		if (objMaterialLib.length() > 0)
		{
			ReadMaterialFile();
		}
		if (!isPhysX) {
			SaveToBinary(binFilePath);
		}
	}

	void OBJLoader::GetMaterial(
		int index,
		std::string& outTextureFileName,
		std::string& outMaterialName,
		XMFLOAT4& outAmbient,
		XMFLOAT4& outDiffuse,
		XMFLOAT4& outSpecular,
		float& outPower) const
	{
		outTextureFileName = material[index].textureFileName;
		outMaterialName = material[index].materialName;
		outAmbient = material[index].ambient;
		outDiffuse = material[index].diffuse;
		outSpecular = material[index].specular;
		outPower = material[index].power;
	}

	bool OBJLoader::ReadOBJFile(const std::string& fileName)
	{
		std::ifstream file(fileName, std::ifstream::in);

		// **** Partie 1 - Lire le fichier en mémoire tampon
		if (!file.is_open())
		{
			return false;
		}

		file.seekg(0, std::ios::end);
		const int dimension = (int)file.tellg();
		file.seekg(0, std::ios::beg);
		if (dimension <= 0)
		{
			return false;
		}

		std::vector<char> buffer(dimension);	// initialisé à '\0'

		file.read(buffer.data(), dimension);

		// **** Partie 2 - Extraire les informations
		std::string str;
		str.reserve(dimension);
		int position = 0;

		while (position < dimension)
		{
			// Le (les) caractere(s) de fin de ligne peuvent changer selon les formats
			while (position < dimension && buffer[position] != '\n')
			{
				str.push_back(buffer[position]);
				++position;
			}

			str.push_back('\0');
			++position;

			if (str.length() > 0)
			{
				ProcessOBJLine(str);
			}
			str.clear();
		}

		subsetIndex.push_back(static_cast<int>(tabIndex.size()));

		return true;
	}

	bool OBJLoader::ReadMaterialFile()
	{
		std::ifstream file( objMaterialLib, std::ifstream::in);

		// Partie 1 - Lecture du fichier materiel en tampon
		if (!file.is_open())
		{
			std::cerr << "ChargeurOBJ : impossible d'ouvrir le fichier de matériaux \"" << objMaterialLib
				<< "\" : " << std::generic_category().message(errno) << '\n';

			return false;
		}

		file.seekg(0, std::ios::end);
		const int dimension = (int)file.tellg();
		file.seekg(0, std::ios::beg);
		if (dimension <= 0)
		{
			return false;
		}

		std::vector<char> buffer(dimension);	// initialisé à '\0'

		file.read(buffer.data(), dimension);

		// **** Partie 2 extraire les informations
		std::string str;
		str.reserve(dimension);
		int position = 0;

		while (position < dimension)
		{
			// Le (les) caractere(s) de fin de ligne peuvent changer selon les formats
			while (position < dimension && buffer[position] != '\n')
			{
				str.push_back(buffer[position]);
				++position;
			}

			str.push_back('\0');
			++position;

			if (str.length() > 0)
			{
				ProcessMATLine(str);
			}
			str.clear();
		}

		return true;
	}

	void OBJLoader::ProcessOBJLine(const std::string& instr)
	{
		OBJVertexInfo faceVertex;
		int slashCount = 0;
		std::string sPoly;

		char car;
		std::istringstream iss(instr);

		car = static_cast<char>(iss.get());
		switch (car)
		{
		case '#':					// Commentaires
			// On ne fait rien
			break;

		case 'v':	//  v?
			car = static_cast<char>(iss.get());
			if (car == ' ')	  // v - position de sommet
			{
				float x, y, z;

				Extract(iss, x, y, z);

				// Si le modèle est main droite, on inverse le Z
				positions.emplace_back(x, y, isLeftHanded ? z : z * -1.0f);
			}

			if (car == 't')	//vt - coordonnées d'application de texture
			{
				float tu, tv;

				iss.get();
				Extract(iss, tu, tv);

				// Si le modèle est main droite, on inverse le tv
				texCoords.emplace_back(tu, isLeftHanded ? tv : 1.0f - tv);

				hasTexCoords = true;
			}

			if (car == 'n')	// vn - normale
			{
				XMFLOAT3 v;

				iss.get();
				Extract(iss, v.x, v.y, v.z);

				XMVECTOR vt = XMLoadFloat3(&v);
				vt = XMVector3Normalize(vt);
				XMStoreFloat3(&v, vt);

				normals.emplace_back(v.x, v.y, isLeftHanded ? v.z : v.z * -1.0f);

				hasNormals = true;
			}
			break;

			// Groupe  (Subset)
		//case 'o':
		//case 'g':	// g - definir un groupe
		//	car = iss.get();

		//	// On ne prend pas en note le nom du groupe (il est optionnel)
		//	// ... Mais ça pourrait être intéressant pour des animations spécifiques.
		//	subsetIndex.push_back(static_cast<int>(tabIndex.size()));  // Point de départ des indices pour ce subset
		//	subsetCount++;
		//	materialName.push_back(std::string("")); // On s'assure d'avoir un nom de materiau pour chaque subset
		//	break;

			// Les sommets et index des polygones (Faces)
		case 'f':	// f - pour face (en réalité un triangle - presque toujours!!!)
			car = static_cast<char>(iss.get());		// Sauter le blanc
			car = static_cast<char>(iss.get());      // Premier caractère

			while (car != '\0')
			{
				sPoly += car;				// Construire la chaine polygone
				if (car == '/')
				{
					slashCount++;
				}// Compter les /
				car = static_cast<char>(iss.get());			// Caractère suivant
			}

			if (slashCount > 6)
			{
				throw std::runtime_error("Bad triangle format.");; // Pas un triangle
			}

			// Identifier les 3 sommets
			int tabIndexTemp[3];
			for (int i = 0; i < 3; ++i)
			{
				ExtractVertex(sPoly,
					faceVertex.positionIndex,
					faceVertex.texCoordIndex,
					faceVertex.normalIndex,
					hasTexCoords, hasNormals);

				// Les indices peuvent être relatifs à la fin
				if (faceVertex.positionIndex < 0)
				{
					faceVertex.positionIndex = static_cast<int>(positions.size()) + faceVertex.positionIndex;
				}
				if (faceVertex.normalIndex < 0)
				{
					faceVertex.normalIndex = static_cast<int>(normals.size()) + faceVertex.normalIndex;
				}
				if (faceVertex.texCoordIndex < 0)
				{
					faceVertex.texCoordIndex = static_cast<int>(texCoords.size()) + faceVertex.texCoordIndex;
				}

				const size_t pos = sPoly.find(' ');

				sPoly = sPoly.substr(pos + 1);

				//int index = FindVertex(faceVertex);
				//if (index == -1)
				//{
				//	tabVertexInfo.push_back(faceVertex);
				//	index = static_cast<int>(tabVertexInfo.size()) - 1;
				//}

				tabVertexInfo.push_back(faceVertex);
				const int index = static_cast<int>(tabVertexInfo.size()) - 1;

				tabIndexTemp[i] = index;
			}

			if (isCullingInverted)
			{
				const int temp = tabIndexTemp[0];
				tabIndexTemp[0] = tabIndexTemp[2];
				tabIndexTemp[2] = temp;
			}

			for (int i = 0; i < 3; ++i)
			{
				tabIndex.push_back(tabIndexTemp[i]);
			}

			break;

		case 'm':	// mtllib - nom du fichier MATERIAL
		{
			std::string test;
			iss >> test;
			if (test == "tllib")
			{
				iss >> objMaterialLib;
			}
			if (objMaterialLib[0] == '.')
			{
				objMaterialLib.erase(0, 1);
			}
			if (objMaterialLib[0] == '/')
			{
				objMaterialLib.erase(0, 1);
			}

			objMaterialLib = modelPath + objMaterialLib;
		}

		break;

		case 'u':	//usemtl - which material to use
		{
			subsetIndex.push_back(static_cast<int>(tabIndex.size()));  // Point de départ des indices pour ce subset
			subsetCount++;
			materialName.push_back(std::string("")); // On s'assure d'avoir un nom de materiau pour chaque subset

			std::string str;
			iss >> str;
			if (str == "semtl")
			{
				iss >> str;
				materialName[subsetCount - 1] = str;
			};

			
		}

		break;

		default:
			break;
		}
	}

	void OBJLoader::ProcessMATLine(const std::string& instr)
	{
		char car;
		std::istringstream iss(instr);

		car = static_cast<char>(iss.get());
		switch (car)
		{
		case '#':		// Commentaires
			// On ne fait rien
			break;

		case 'd':   // d - Tranparence , peut aussi être Tr
		{
			car = static_cast<char>(iss.get()); // Oter le blanc
			float transparency;
			iss >> transparency;

			material[materialCount - 1].ambient.w = transparency;
			material[materialCount - 1].diffuse.w = transparency;
			material[materialCount - 1].specular.w = transparency;

			if (transparency < 1.0f)
			{
				material[materialCount - 1].isTransparent = true;
			}
		}
		break;

		case 'K':
			car = static_cast<char>(iss.get());

			if (car == 'a')	// Couleur ambiante
			{
				car = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[materialCount - 1].ambient.x;
				iss >> material[materialCount - 1].ambient.y;
				iss >> material[materialCount - 1].ambient.z;
			}

			if (car == 'd')	// Couleur diffuse
			{
				car = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[materialCount - 1].diffuse.x;
				iss >> material[materialCount - 1].diffuse.y;
				iss >> material[materialCount - 1].diffuse.z;
			}

			if (car == 's')	// Couleur speculaire
			{
				car = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[materialCount - 1].specular.x;
				iss >> material[materialCount - 1].specular.y;
				iss >> material[materialCount - 1].specular.z;
			}
			break;

		case 'm':   // mapKD
		{
			std::string str;
			iss >> str;

			if (str == "ap_Kd")
			{
				material[materialCount - 1].textureFileName = modelPath;
				iss.get();	// oter blanc

				// Nom du fichier (et chemin) Lecture «car. par car.» parce qu'il peut y avoir des blancs
				car = static_cast<char>(iss.get());

				while (!iss.eof())
				{
					material[materialCount - 1].textureFileName += car;
					car = static_cast<char>(iss.get());
				}
			}

			if (str == "ap_d")
			{
				material[materialCount - 1].isTransparent = true;
			}

		}
		break;

		case 'n':	// newmtl - Nouveau matériau
		{
			std::string str;
			iss >> str;

			if (str == "ewmtl")
			{
				car = static_cast<char>(iss.get());

				// Nouveau matériau
				OBJMaterial tempMat;
				material.push_back(tempMat);
				iss >> material[materialCount].materialName;
				materialCount++;
			}

		}
		break;

		case 'N':     // Ns - Puissance de spécularité
		{
			car = static_cast<char>(iss.get());

			if (car == 's')
			{
				iss >> material[materialCount - 1].power;
			}

		}
		break;

		case 'T':   // Tr - Tranparence , peut aussi être d
			car = static_cast<char>(iss.get());
			if (car == 'r')
			{
				car = static_cast<char>(iss.get());	// Oter le blanc
				float transparency;
				iss >> transparency;

				material[materialCount - 1].ambient.w = transparency;
				material[materialCount - 1].diffuse.w = transparency;
				material[materialCount - 1].specular.w = transparency;

				if (transparency > 0.0f)
				{
					material[materialCount - 1].isTransparent = true;
				}
			}
			break;

		default:
			break;
		}

	}

	int OBJLoader::FindVertex(const OBJVertexInfo& vertex) noexcept
	{
		int index = 0;  // Pas trouvé
		bool isFound = false;

		while (index < tabVertexInfo.size() && !isFound)
		{
			if (tabVertexInfo[index].positionIndex == vertex.positionIndex &&
				tabVertexInfo[index].normalIndex == vertex.normalIndex)
			{
				isFound = true;
			}
			else
			{
				index++;
			}
		}
		if (!isFound)
		{
			index = -1;
		}

		return index;
	}

	// Serialize and save to binary (cache optionnel : en cas d'échec d'écriture, le modèle sera relu depuis l'OBJ)
	void OBJLoader::SaveToBinary(const std::filesystem::path& binFilePath) const {
		std::ofstream outFile(binFilePath, std::ios::binary);
		if (!outFile) {
			return;
		}

		// Serialize positions
		const size_t positionCount = positions.size();
		outFile.write(reinterpret_cast<const char*>(&positionCount), sizeof(positionCount));
		outFile.write(reinterpret_cast<const char*>(positions.data()), positionCount * sizeof(XMFLOAT3));

		// Serialize texture coordinates
		const size_t texCoordCount = texCoords.size();
		outFile.write(reinterpret_cast<const char*>(&texCoordCount), sizeof(texCoordCount));
		outFile.write(reinterpret_cast<const char*>(texCoords.data()), texCoordCount * sizeof(XMFLOAT2));

		// Serialize normals
		const size_t normalCount = normals.size();
		outFile.write(reinterpret_cast<const char*>(&normalCount), sizeof(normalCount));
		outFile.write(reinterpret_cast<const char*>(normals.data()), normalCount * sizeof(XMFLOAT3));

		// Serialize vertex info
		const size_t vertexInfoCount = tabVertexInfo.size();
		outFile.write(reinterpret_cast<const char*>(&vertexInfoCount), sizeof(vertexInfoCount));
		outFile.write(reinterpret_cast<const char*>(tabVertexInfo.data()), vertexInfoCount * sizeof(OBJVertexInfo));

		// Serialize indices
		const size_t indexCount = tabIndex.size();
		outFile.write(reinterpret_cast<const char*>(&indexCount), sizeof(indexCount));
		outFile.write(reinterpret_cast<const char*>(tabIndex.data()), indexCount * sizeof(int));

		// Serialize subindices
		const size_t subsetIndexCount = subsetIndex.size();
		outFile.write(reinterpret_cast<const char*>(&subsetIndexCount), sizeof(subsetIndexCount));
		outFile.write(reinterpret_cast<const char*>(subsetIndex.data()), subsetIndexCount * sizeof(int));

		// Serialize materials
		//size_t binMaterialCount = material.size();
		//outFile.write(reinterpret_cast<const char*>(&binMaterialCount), sizeof(binMaterialCount));
		//outFile.write(reinterpret_cast<const char*>(material.data()), binMaterialCount * sizeof(OBJMaterial));
		// Materials
		const size_t binMaterialCount = material.size();
		outFile.write(reinterpret_cast<const char*>(&binMaterialCount), sizeof(binMaterialCount));
		for (const auto& mat : material) {
			// Write strings
			const size_t textureNameLength = mat.textureFileName.size();
			outFile.write(reinterpret_cast<const char*>(&textureNameLength), sizeof(textureNameLength));
			outFile.write(mat.textureFileName.data(), textureNameLength);

			const size_t materialNameLength = mat.materialName.size();
			outFile.write(reinterpret_cast<const char*>(&materialNameLength), sizeof(materialNameLength));
			outFile.write(mat.materialName.data(), materialNameLength);

			// Write other properties
			outFile.write(reinterpret_cast<const char*>(&mat.ambient), sizeof(mat.ambient));
			outFile.write(reinterpret_cast<const char*>(&mat.diffuse), sizeof(mat.diffuse));
			outFile.write(reinterpret_cast<const char*>(&mat.specular), sizeof(mat.specular));
			outFile.write(reinterpret_cast<const char*>(&mat.power), sizeof(mat.power));
			outFile.write(reinterpret_cast<const char*>(&mat.isTransparent), sizeof(mat.isTransparent));
		}

		// Serialize materialCount
		outFile.write(reinterpret_cast<const char*>(&materialCount), sizeof(materialCount));

		// Serialize other relevant fields
		outFile.write(reinterpret_cast<const char*>(&subsetCount), sizeof(subsetCount));

		// Material Library String
		const size_t materialLibLength = objMaterialLib.size();
		outFile.write(reinterpret_cast<const char*>(&materialLibLength), sizeof(materialLibLength));
		outFile.write(objMaterialLib.data(), materialLibLength);

		// Material Names Vector
		const size_t materialNameCount = materialName.size();
		outFile.write(reinterpret_cast<const char*>(&materialNameCount), sizeof(materialNameCount));
		for (const auto& name : materialName) {
			const size_t nameLength = name.size();
			outFile.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
			outFile.write(name.data(), nameLength);
		}
	}

	// Deserialize and load from binary
	bool OBJLoader::LoadFromBinary(const std::filesystem::path& binFilePath) {
		std::ifstream inFile(binFilePath, std::ios::binary);
		if (!inFile) {
			return false;  // Binary file doesn't exist
		}

		// Deserialize positions
		size_t positionCount;
		inFile.read(reinterpret_cast<char*>(&positionCount), sizeof(positionCount));
		positions.resize(positionCount);
		inFile.read(reinterpret_cast<char*>(positions.data()), positionCount * sizeof(XMFLOAT3));

		// Deserialize texture coordinates
		size_t texCoordCount;
		inFile.read(reinterpret_cast<char*>(&texCoordCount), sizeof(texCoordCount));
		texCoords.resize(texCoordCount);
		inFile.read(reinterpret_cast<char*>(texCoords.data()), texCoordCount * sizeof(XMFLOAT2));

		// Deserialize normals
		size_t normalCount;
		inFile.read(reinterpret_cast<char*>(&normalCount), sizeof(normalCount));
		normals.resize(normalCount);
		inFile.read(reinterpret_cast<char*>(normals.data()), normalCount * sizeof(XMFLOAT3));

		// Deserialize vertex info
		size_t vertexInfoCount;
		inFile.read(reinterpret_cast<char*>(&vertexInfoCount), sizeof(vertexInfoCount));
		tabVertexInfo.resize(vertexInfoCount);
		inFile.read(reinterpret_cast<char*>(tabVertexInfo.data()), vertexInfoCount * sizeof(OBJVertexInfo));

		// Deserialize indices
		size_t indexCount;
		inFile.read(reinterpret_cast<char*>(&indexCount), sizeof(indexCount));
		tabIndex.resize(indexCount);
		inFile.read(reinterpret_cast<char*>(tabIndex.data()), indexCount * sizeof(int));

		// Deserialize subsetIndices
		size_t subsetIndexCount;
		inFile.read(reinterpret_cast<char*>(&subsetIndexCount), sizeof(subsetIndexCount));
		subsetIndex.resize(subsetIndexCount);
		inFile.read(reinterpret_cast<char*>(subsetIndex.data()), subsetIndexCount * sizeof(int));

		//// Deserialize materials
		//size_t binMaterialCount;
		//inFile.read(reinterpret_cast<char*>(&binMaterialCount), sizeof(binMaterialCount));
		//material.resize(binMaterialCount);
		//inFile.read(reinterpret_cast<char*>(material.data()), binMaterialCount * sizeof(OBJMaterial));
		// Materials
		size_t binMaterialCount;
		inFile.read(reinterpret_cast<char*>(&binMaterialCount), sizeof(binMaterialCount));
		if (binMaterialCount > 1'000) {
			throw std::runtime_error("Unrealistic material count in binary file.");
		}
		material.resize(binMaterialCount);

		for (auto& mat : material) {
			// Read strings
			size_t textureNameLength;
			inFile.read(reinterpret_cast<char*>(&textureNameLength), sizeof(textureNameLength));
			if (textureNameLength > 1'000) {
				throw std::runtime_error("Unrealistic texture name length in binary file.");
			}
			mat.textureFileName.resize(textureNameLength);
			inFile.read(mat.textureFileName.data(), textureNameLength);

			size_t materialNameLength;
			inFile.read(reinterpret_cast<char*>(&materialNameLength), sizeof(materialNameLength));
			if (materialNameLength > 1'000) {
				throw std::runtime_error("Unrealistic material name length in binary file.");
			}
			mat.materialName.resize(materialNameLength);
			inFile.read(mat.materialName.data(), materialNameLength);

			// Read other properties
			inFile.read(reinterpret_cast<char*>(&mat.ambient), sizeof(mat.ambient));
			inFile.read(reinterpret_cast<char*>(&mat.diffuse), sizeof(mat.diffuse));
			inFile.read(reinterpret_cast<char*>(&mat.specular), sizeof(mat.specular));
			inFile.read(reinterpret_cast<char*>(&mat.power), sizeof(mat.power));
			inFile.read(reinterpret_cast<char*>(&mat.isTransparent), sizeof(mat.isTransparent));
		}

		// materialCount
		inFile.read(reinterpret_cast<char*>(&materialCount), sizeof(materialCount));

		// Deserialize other relevant fields
		inFile.read(reinterpret_cast<char*>(&subsetCount), sizeof(subsetCount));

		// Material Library String
		size_t materialLibLength;
		inFile.read(reinterpret_cast<char*>(&materialLibLength), sizeof(materialLibLength));
		objMaterialLib.resize(materialLibLength);
		inFile.read(objMaterialLib.data(), materialLibLength);

		// Material Names Vector
		size_t materialNameCount;
		inFile.read(reinterpret_cast<char*>(&materialNameCount), sizeof(materialNameCount));
		materialName.resize(materialNameCount);
		for (auto& name : materialName) {
			size_t nameLength;
			inFile.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
			name.resize(nameLength);
			inFile.read(name.data(), nameLength);
		}

		return true;
	}

} // namespace RocketRace
