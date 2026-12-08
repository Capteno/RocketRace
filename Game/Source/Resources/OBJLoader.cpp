#include "stdafx.h"
#include "Resources/OBJLoader.h"

#include "Resources/Loader.h"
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
	bool from_string(T& t,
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
	void ExtractVertex(const std::string& s, T& f1, T& f2, T& f3, bool bTC, bool bN)
	{
		std::istringstream iss(s);
		iss >> std::dec >> f1;
		if (bTC || bN)
		{
			iss.get();
			if (bTC) iss >> std::dec >> f2;
			if (bN)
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
		modelPath = param.PathName;
		sourcePath = param.PathName + param.FileName;
		const std::filesystem::path binFilePath = CachePath(modelPath + param.FileName, "_Mesh.cache");

		if ( !isPhysX && LoadFromBinary(binFilePath)) {
			//Successfully loaded from binary
			return;
		}

		// Les indices de OBJ commencent à 1
		Position.emplace_back(0.0f, 0.0f, 0.0f);
		TexCoord.emplace_back(0.0f, 0.0f);
		Normals.emplace_back(0.0f, 0.0f, 0.0f);

		SubsetCount = 0;
		MaterialCount = 0;
		bNormals = false;
		bTexCoord = false;
		bInvertCulling = param.bInvertCulling;
		bLeftHanded = param.bLeftHanded;

		ReadOBJFile(modelPath + param.FileName);

		if (OBJMaterialLib.length() > 0)
		{
			ReadMaterialFile();
		}
		if (!isPhysX) {
			SaveToBinary(binFilePath);
		}
	}

	void OBJLoader::GetMaterial(
		int _i,
		std::string& _TextureFileName,
		std::string& _MaterialName,
		XMFLOAT4& _Ambient,
		XMFLOAT4& _Diffuse,
		XMFLOAT4& _Specular,
		float& _Power) const
	{
		_TextureFileName = material[_i].TextureFileName;
		_MaterialName = material[_i].MaterialName;
		_Ambient = material[_i].Ambient;
		_Diffuse = material[_i].Diffuse;
		_Specular = material[_i].Specular;
		_Power = material[_i].Power;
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

		SubsetIndex.push_back(static_cast<int>(tabIndex.size()));

		return true;
	}

	bool OBJLoader::ReadMaterialFile()
	{
		std::ifstream file( OBJMaterialLib, std::ifstream::in);

		// Partie 1 - Lecture du fichier materiel en tampon
		if (!file.is_open())
		{
			std::cerr << "ChargeurOBJ : impossible d'ouvrir le fichier de matériaux \"" << OBJMaterialLib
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

	void OBJLoader::ProcessOBJLine(const std::string& Instr)
	{
		OBJVertexInfo faceVertex;
		int nbrSlash = 0;
		std::string sPoly;

		char car;
		std::istringstream iss(Instr);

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
				Position.emplace_back(x, y, bLeftHanded ? z : z * -1.0f);
			}

			if (car == 't')	//vt - coordonnées d'application de texture
			{
				float tu, tv;

				iss.get();
				Extract(iss, tu, tv);

				// Si le modèle est main droite, on inverse le tv
				TexCoord.emplace_back(tu, bLeftHanded ? tv : 1.0f - tv);

				bTexCoord = true;
			}

			if (car == 'n')	// vn - normale
			{
				XMFLOAT3 v;

				iss.get();
				Extract(iss, v.x, v.y, v.z);

				XMVECTOR vt = XMLoadFloat3(&v);
				vt = XMVector3Normalize(vt);
				XMStoreFloat3(&v, vt);

				Normals.emplace_back(v.x, v.y, bLeftHanded ? v.z : v.z * -1.0f);

				bNormals = true;
			}
			break;

			// Groupe  (Subset)
		//case 'o':
		//case 'g':	// g - definir un groupe
		//	car = iss.get();

		//	// On ne prend pas en note le nom du groupe (il est optionnel)
		//	// ... Mais ça pourrait être intéressant pour des animations spécifiques.
		//	SubsetIndex.push_back(static_cast<int>(tabIndex.size()));  // Point de départ des indices pour ce subset
		//	SubsetCount++;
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
					nbrSlash++;
				}// Compter les /
				car = static_cast<char>(iss.get());			// Caractère suivant
			}

			if (nbrSlash > 6)
			{
				throw 25; // Pas un triangle
			}

			// Identifier les 3 sommets
			int tabIndexTemp[3];
			for (int i = 0; i < 3; ++i)
			{
				ExtractVertex(sPoly,
					faceVertex.PositionIndex,
					faceVertex.TextCoordIndex,
					faceVertex.NormalIndex,
					bTexCoord, bNormals);

				// Les indices peuvent être relatifs à la fin
				if (faceVertex.PositionIndex < 0)
				{
					faceVertex.PositionIndex = static_cast<int>(Position.size()) + faceVertex.PositionIndex;
				}
				if (faceVertex.NormalIndex < 0)
				{
					faceVertex.NormalIndex = static_cast<int>(Normals.size()) + faceVertex.NormalIndex;
				}
				if (faceVertex.TextCoordIndex < 0)
				{
					faceVertex.TextCoordIndex = static_cast<int>(TexCoord.size()) + faceVertex.TextCoordIndex;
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

			if (bInvertCulling)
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
				iss >> OBJMaterialLib;
			}
			if (OBJMaterialLib[0] == '.')
			{
				OBJMaterialLib.erase(0, 1);
			}
			if (OBJMaterialLib[0] == '/')
			{
				OBJMaterialLib.erase(0, 1);
			}

			OBJMaterialLib = modelPath + OBJMaterialLib;
		}

		break;

		case 'u':	//usemtl - which material to use
		{
			SubsetIndex.push_back(static_cast<int>(tabIndex.size()));  // Point de départ des indices pour ce subset
			SubsetCount++;
			materialName.push_back(std::string("")); // On s'assure d'avoir un nom de materiau pour chaque subset

			std::string str;
			iss >> str;
			if (str == "semtl")
			{
				iss >> str;
				materialName[SubsetCount - 1] = str;
			};

			
		}

		break;

		default:
			break;
		}
	}

	void OBJLoader::ProcessMATLine(const std::string& Instr)
	{
		char car;
		std::istringstream iss(Instr);

		car = static_cast<char>(iss.get());
		switch (car)
		{
		case '#':		// Commentaires
			// On ne fait rien
			break;

		case 'd':   // d - Tranparence , peut aussi être Tr
		{
			car = static_cast<char>(iss.get()); // Oter le blanc
			float Transparency;
			iss >> Transparency;

			material[MaterialCount - 1].Ambient.w = Transparency;
			material[MaterialCount - 1].Diffuse.w = Transparency;
			material[MaterialCount - 1].Specular.w = Transparency;

			if (Transparency < 1.0f)
			{
				material[MaterialCount - 1].Transparent = true;
			}
		}
		break;

		case 'K':
			car = static_cast<char>(iss.get());

			if (car == 'a')	// Couleur ambiante
			{
				car = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[MaterialCount - 1].Ambient.x;
				iss >> material[MaterialCount - 1].Ambient.y;
				iss >> material[MaterialCount - 1].Ambient.z;
			}

			if (car == 'd')	// Couleur diffuse
			{
				car = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[MaterialCount - 1].Diffuse.x;
				iss >> material[MaterialCount - 1].Diffuse.y;
				iss >> material[MaterialCount - 1].Diffuse.z;
			}

			if (car == 's')	// Couleur speculaire
			{
				car = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[MaterialCount - 1].Specular.x;
				iss >> material[MaterialCount - 1].Specular.y;
				iss >> material[MaterialCount - 1].Specular.z;
			}
			break;

		case 'm':   // mapKD
		{
			std::string str;
			iss >> str;

			if (str == "ap_Kd")
			{
				material[MaterialCount - 1].TextureFileName = modelPath;
				iss.get();	// oter blanc

				// Nom du fichier (et chemin) Lecture «car. par car.» parce qu'il peut y avoir des blancs
				car = static_cast<char>(iss.get());

				while (!iss.eof())
				{
					material[MaterialCount - 1].TextureFileName += car;
					car = static_cast<char>(iss.get());
				}
			}

			if (str == "ap_d")
			{
				material[MaterialCount - 1].Transparent = true;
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
				iss >> material[MaterialCount].MaterialName;
				MaterialCount++;
			}

		}
		break;

		case 'N':     // Ns - Puissance de spécularité
		{
			car = static_cast<char>(iss.get());

			if (car == 's')
			{
				iss >> material[MaterialCount - 1].Power;
			}

		}
		break;

		case 'T':   // Tr - Tranparence , peut aussi être d
			car = static_cast<char>(iss.get());
			if (car == 'r')
			{
				car = static_cast<char>(iss.get());	// Oter le blanc
				float Transparency;
				iss >> Transparency;

				material[MaterialCount - 1].Ambient.w = Transparency;
				material[MaterialCount - 1].Diffuse.w = Transparency;
				material[MaterialCount - 1].Specular.w = Transparency;

				if (Transparency > 0.0f)
				{
					material[MaterialCount - 1].Transparent = true;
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
		bool found = false;

		while (index < tabVertexInfo.size() && !found)
		{
			if (tabVertexInfo[index].PositionIndex == vertex.PositionIndex &&
				tabVertexInfo[index].NormalIndex == vertex.NormalIndex)
			{
				found = true;
			}
			else
			{
				index++;
			}
		}
		if (!found)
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
		const size_t positionCount = Position.size();
		outFile.write(reinterpret_cast<const char*>(&positionCount), sizeof(positionCount));
		outFile.write(reinterpret_cast<const char*>(Position.data()), positionCount * sizeof(XMFLOAT3));

		// Serialize texture coordinates
		const size_t texCoordCount = TexCoord.size();
		outFile.write(reinterpret_cast<const char*>(&texCoordCount), sizeof(texCoordCount));
		outFile.write(reinterpret_cast<const char*>(TexCoord.data()), texCoordCount * sizeof(XMFLOAT2));

		// Serialize normals
		const size_t normalCount = Normals.size();
		outFile.write(reinterpret_cast<const char*>(&normalCount), sizeof(normalCount));
		outFile.write(reinterpret_cast<const char*>(Normals.data()), normalCount * sizeof(XMFLOAT3));

		// Serialize vertex info
		const size_t vertexInfoCount = tabVertexInfo.size();
		outFile.write(reinterpret_cast<const char*>(&vertexInfoCount), sizeof(vertexInfoCount));
		outFile.write(reinterpret_cast<const char*>(tabVertexInfo.data()), vertexInfoCount * sizeof(OBJVertexInfo));

		// Serialize indices
		const size_t indexCount = tabIndex.size();
		outFile.write(reinterpret_cast<const char*>(&indexCount), sizeof(indexCount));
		outFile.write(reinterpret_cast<const char*>(tabIndex.data()), indexCount * sizeof(int));

		// Serialize subindices
		const size_t subsetIndexCount = SubsetIndex.size();
		outFile.write(reinterpret_cast<const char*>(&subsetIndexCount), sizeof(subsetIndexCount));
		outFile.write(reinterpret_cast<const char*>(SubsetIndex.data()), subsetIndexCount * sizeof(int));

		// Serialize materials
		//size_t materialCount = material.size();
		//outFile.write(reinterpret_cast<const char*>(&materialCount), sizeof(materialCount));
		//outFile.write(reinterpret_cast<const char*>(material.data()), materialCount * sizeof(OBJMaterial));
		// Materials
		const size_t materialCount = material.size();
		outFile.write(reinterpret_cast<const char*>(&materialCount), sizeof(materialCount));
		for (const auto& mat : material) {
			// Write strings
			const size_t textureNameLength = mat.TextureFileName.size();
			outFile.write(reinterpret_cast<const char*>(&textureNameLength), sizeof(textureNameLength));
			outFile.write(mat.TextureFileName.data(), textureNameLength);

			const size_t materialNameLength = mat.MaterialName.size();
			outFile.write(reinterpret_cast<const char*>(&materialNameLength), sizeof(materialNameLength));
			outFile.write(mat.MaterialName.data(), materialNameLength);

			// Write other properties
			outFile.write(reinterpret_cast<const char*>(&mat.Ambient), sizeof(mat.Ambient));
			outFile.write(reinterpret_cast<const char*>(&mat.Diffuse), sizeof(mat.Diffuse));
			outFile.write(reinterpret_cast<const char*>(&mat.Specular), sizeof(mat.Specular));
			outFile.write(reinterpret_cast<const char*>(&mat.Power), sizeof(mat.Power));
			outFile.write(reinterpret_cast<const char*>(&mat.Transparent), sizeof(mat.Transparent));
		}

		// Serialize MaterialCount
		outFile.write(reinterpret_cast<const char*>(&MaterialCount), sizeof(MaterialCount));

		// Serialize other relevant fields
		outFile.write(reinterpret_cast<const char*>(&SubsetCount), sizeof(SubsetCount));

		// Material Library String
		const size_t materialLibLength = OBJMaterialLib.size();
		outFile.write(reinterpret_cast<const char*>(&materialLibLength), sizeof(materialLibLength));
		outFile.write(OBJMaterialLib.data(), materialLibLength);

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
		Position.resize(positionCount);
		inFile.read(reinterpret_cast<char*>(Position.data()), positionCount * sizeof(XMFLOAT3));

		// Deserialize texture coordinates
		size_t texCoordCount;
		inFile.read(reinterpret_cast<char*>(&texCoordCount), sizeof(texCoordCount));
		TexCoord.resize(texCoordCount);
		inFile.read(reinterpret_cast<char*>(TexCoord.data()), texCoordCount * sizeof(XMFLOAT2));

		// Deserialize normals
		size_t normalCount;
		inFile.read(reinterpret_cast<char*>(&normalCount), sizeof(normalCount));
		Normals.resize(normalCount);
		inFile.read(reinterpret_cast<char*>(Normals.data()), normalCount * sizeof(XMFLOAT3));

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
		SubsetIndex.resize(subsetIndexCount);
		inFile.read(reinterpret_cast<char*>(SubsetIndex.data()), subsetIndexCount * sizeof(int));

		//// Deserialize materials
		//size_t materialCount;
		//inFile.read(reinterpret_cast<char*>(&materialCount), sizeof(materialCount));
		//material.resize(materialCount);
		//inFile.read(reinterpret_cast<char*>(material.data()), materialCount * sizeof(OBJMaterial));
		// Materials
		size_t materialCount;
		inFile.read(reinterpret_cast<char*>(&materialCount), sizeof(materialCount));
		if (materialCount > 1'000) {
			throw std::runtime_error("Unrealistic material count in binary file.");
		}
		material.resize(materialCount);

		for (auto& mat : material) {
			// Read strings
			size_t textureNameLength;
			inFile.read(reinterpret_cast<char*>(&textureNameLength), sizeof(textureNameLength));
			if (textureNameLength > 1'000) {
				throw std::runtime_error("Unrealistic texture name length in binary file.");
			}
			mat.TextureFileName.resize(textureNameLength);
			inFile.read(mat.TextureFileName.data(), textureNameLength);

			size_t materialNameLength;
			inFile.read(reinterpret_cast<char*>(&materialNameLength), sizeof(materialNameLength));
			if (materialNameLength > 1'000) {
				throw std::runtime_error("Unrealistic material name length in binary file.");
			}
			mat.MaterialName.resize(materialNameLength);
			inFile.read(mat.MaterialName.data(), materialNameLength);

			// Read other properties
			inFile.read(reinterpret_cast<char*>(&mat.Ambient), sizeof(mat.Ambient));
			inFile.read(reinterpret_cast<char*>(&mat.Diffuse), sizeof(mat.Diffuse));
			inFile.read(reinterpret_cast<char*>(&mat.Specular), sizeof(mat.Specular));
			inFile.read(reinterpret_cast<char*>(&mat.Power), sizeof(mat.Power));
			inFile.read(reinterpret_cast<char*>(&mat.Transparent), sizeof(mat.Transparent));
		}

		// MaterialCount
		inFile.read(reinterpret_cast<char*>(&MaterialCount), sizeof(MaterialCount));

		// Deserialize other relevant fields
		inFile.read(reinterpret_cast<char*>(&SubsetCount), sizeof(SubsetCount));

		// Material Library String
		size_t materialLibLength;
		inFile.read(reinterpret_cast<char*>(&materialLibLength), sizeof(materialLibLength));
		OBJMaterialLib.resize(materialLibLength);
		inFile.read(OBJMaterialLib.data(), materialLibLength);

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
