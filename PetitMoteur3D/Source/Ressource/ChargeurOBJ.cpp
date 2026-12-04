#include "stdafx.h"
#include "Ressource/ChargeurOBJ.h"

#include "Ressource/Chargeur.h"

#include <cerrno>
#include <cstring>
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
	bool Extraire(std::istringstream& iss, T& f1)
	{
		return !(iss >> std::dec >> f1).fail();
	}

	template <class T>
	bool Extraire(std::istringstream& iss, T& f1, T& f2)
	{
		return !(iss >> std::dec >> f1 >> std::dec >> f2).fail();
	}

	template <class T>
	bool Extraire(std::istringstream& iss, T& f1, T& f2, T& f3)
	{
		return !(iss >> std::dec >> f1 >> std::dec >> f2 >> std::dec >> f3).fail();
	}

	template <class T>
	void ExtraireSommet(const std::string& s, T& f1, T& f2, T& f3, bool bTC, bool bN)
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

namespace PM3D
{

	void ChargeurOBJ::Chargement(const ParametresChargement& param, bool isPhysX)
	{
		// On suppose que tout est au même endroit 
		cheminModele = param.NomChemin;
		std::string binFilePath = cheminModele + param.NomFichier + "_Mesh.cache";

		if ( !isPhysX && LoadFromBinary(binFilePath)) {
			//Successfully loaded from binary
			return;
		}

		// Les indices de OBJ commencent à 1
		Position.emplace_back(0.0f, 0.0f, 0.0f);
		CoordTex.emplace_back(0.0f, 0.0f);
		Normale.emplace_back(0.0f, 0.0f, 0.0f);

		NombreSubset = 0;
		NombreMateriaux = 0;
		bNormales = false;
		bCoordTex = false;
		bInverserCulling = param.bInverserCulling;
		bMainGauche = param.bMainGauche;

		LireFichier(cheminModele + param.NomFichier);

		if (OBJMaterialLib.length() > 0)
		{
			LireFichierMateriel();
		}
		if (!isPhysX) {
			SaveToBinary(binFilePath);
		}
	}

	void ChargeurOBJ::GetMaterial(
		int _i,
		std::string& _NomFichierTexture,
		std::string& _NomMateriau,
		XMFLOAT4& _Ambient,
		XMFLOAT4& _Diffuse,
		XMFLOAT4& _Specular,
		float& _Puissance) const
	{
		_NomFichierTexture = material[_i].NomFichierTexture;
		_NomMateriau = material[_i].NomMateriau;
		_Ambient = material[_i].Ambient;
		_Diffuse = material[_i].Diffuse;
		_Specular = material[_i].Specular;
		_Puissance = material[_i].Puissance;
	}

	bool ChargeurOBJ::LireFichier(const std::string& nomFichier)
	{
		std::ifstream fichier(nomFichier, std::ifstream::in);

		// **** Partie 1 - Lire le fichier en mémoire tampon
		if (!fichier.is_open())
		{
			return false;
		}

		fichier.seekg(0, std::ios::end);
		const int dimension = (int)fichier.tellg();
		fichier.seekg(0, std::ios::beg);
		if (dimension <= 0)
		{
			return false;
		}

		std::vector<char> tampon(dimension);	// initialisé à '\0'

		fichier.read(tampon.data(), dimension);

		// **** Partie 2 - Extraire les informations
		std::string str;
		str.reserve(dimension);
		int position = 0;

		while (position < dimension)
		{
			// Le (les) caractere(s) de fin de ligne peuvent changer selon les formats
			while (position < dimension && tampon[position] != '\n')
			{
				str.push_back(tampon[position]);
				++position;
			}

			str.push_back('\0');
			++position;

			if (str.length() > 0)
			{
				TraiterLigneOBJ(str);
			}
			str.clear();
		}

		SubsetIndex.push_back(static_cast<int>(tabIndex.size()));

		return true;
	}

	bool ChargeurOBJ::LireFichierMateriel()
	{
		std::ifstream fichier( OBJMaterialLib, std::ifstream::in);

		// Partie 1 - Lecture du fichier materiel en tampon
		if (!fichier.is_open())
		{
			std::cerr << "ChargeurOBJ : impossible d'ouvrir le fichier de matériaux \"" << OBJMaterialLib
				<< "\" : " << std::generic_category().message(errno) << '\n';

			return false;
		}

		fichier.seekg(0, std::ios::end);
		const int dimension = (int)fichier.tellg();
		fichier.seekg(0, std::ios::beg);
		if (dimension <= 0)
		{
			return false;
		}

		std::vector<char> tampon(dimension);	// initialisé à '\0'

		fichier.read(tampon.data(), dimension);

		// **** Partie 2 extraire les informations
		std::string str;
		str.reserve(dimension);
		int position = 0;

		while (position < dimension)
		{
			// Le (les) caractere(s) de fin de ligne peuvent changer selon les formats
			while (position < dimension && tampon[position] != '\n')
			{
				str.push_back(tampon[position]);
				++position;
			}

			str.push_back('\0');
			++position;

			if (str.length() > 0)
			{
				TraiterLigneMAT(str);
			}
			str.clear();
		}

		return true;
	}

	void ChargeurOBJ::TraiterLigneOBJ(const std::string& Instr)
	{
		OBJVertexInfo faceVertex;
		int nbrSlash = 0;
		std::string sPoly;

		char leCar;
		std::istringstream iss(Instr);

		leCar = static_cast<char>(iss.get());
		switch (leCar)
		{
		case '#':					// Commentaires
			// On ne fait rien
			break;

		case 'v':	//  v?
			leCar = static_cast<char>(iss.get());
			if (leCar == ' ')	  // v - position de sommet
			{
				float x, y, z;

				Extraire(iss, x, y, z);

				// Si le modèle est main droite, on inverse le Z
				Position.emplace_back(x, y, bMainGauche ? z : z * -1.0f);
			}

			if (leCar == 't')	//vt - coordonnées d'application de texture
			{
				float tu, tv;

				iss.get();
				Extraire(iss, tu, tv);

				// Si le modèle est main droite, on inverse le tv
				CoordTex.emplace_back(tu, bMainGauche ? tv : 1.0f - tv);

				bCoordTex = true;
			}

			if (leCar == 'n')	// vn - normale
			{
				XMFLOAT3 v;

				iss.get();
				Extraire(iss, v.x, v.y, v.z);

				XMVECTOR vt = XMLoadFloat3(&v);
				vt = XMVector3Normalize(vt);
				XMStoreFloat3(&v, vt);

				Normale.emplace_back(v.x, v.y, bMainGauche ? v.z : v.z * -1.0f);

				bNormales = true;
			}
			break;

			// Groupe  (Subset)
		//case 'o':
		//case 'g':	// g - definir un groupe
		//	leCar = iss.get();

		//	// On ne prend pas en note le nom du groupe (il est optionnel)
		//	// ... Mais ça pourrait être intéressant pour des animations spécifiques.
		//	SubsetIndex.push_back(static_cast<int>(tabIndex.size()));  // Point de départ des indices pour ce subset
		//	NombreSubset++;
		//	materialName.push_back(std::string("")); // On s'assure d'avoir un nom de materiau pour chaque subset
		//	break;

			// Les sommets et index des polygones (Faces)
		case 'f':	// f - pour face (en réalité un triangle - presque toujours!!!)
			leCar = static_cast<char>(iss.get());		// Sauter le blanc
			leCar = static_cast<char>(iss.get());      // Premier caractère

			while (leCar != '\0')
			{
				sPoly += leCar;				// Construire la chaine polygone
				if (leCar == '/')
				{
					nbrSlash++;
				}// Compter les /
				leCar = static_cast<char>(iss.get());			// Caractère suivant
			}

			if (nbrSlash > 6)
			{
				throw 25; // Pas un triangle
			}

			// Identifier les 3 sommets
			int tabIndexTemp[3];
			for (int i = 0; i < 3; ++i)
			{
				ExtraireSommet(sPoly,
					faceVertex.PositionIndex,
					faceVertex.TextCoordIndex,
					faceVertex.NormalIndex,
					bCoordTex, bNormales);

				// Les indices peuvent être relatifs à la fin
				if (faceVertex.PositionIndex < 0)
				{
					faceVertex.PositionIndex = static_cast<int>(Position.size()) + faceVertex.PositionIndex;
				}
				if (faceVertex.NormalIndex < 0)
				{
					faceVertex.NormalIndex = static_cast<int>(Normale.size()) + faceVertex.NormalIndex;
				}
				if (faceVertex.TextCoordIndex < 0)
				{
					faceVertex.TextCoordIndex = static_cast<int>(CoordTex.size()) + faceVertex.TextCoordIndex;
				}

				const size_t pos = sPoly.find(' ');

				sPoly = sPoly.substr(pos + 1);

				//int index = TrouverVertex(faceVertex);
				//if (index == -1)
				//{
				//	tabVertexInfo.push_back(faceVertex);
				//	index = static_cast<int>(tabVertexInfo.size()) - 1;
				//}

				tabVertexInfo.push_back(faceVertex);
				const int index = static_cast<int>(tabVertexInfo.size()) - 1;

				tabIndexTemp[i] = index;
			}

			if (bInverserCulling)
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

			OBJMaterialLib = cheminModele + OBJMaterialLib;
		}

		break;

		case 'u':	//usemtl - which material to use
		{
			SubsetIndex.push_back(static_cast<int>(tabIndex.size()));  // Point de départ des indices pour ce subset
			NombreSubset++;
			materialName.push_back(std::string("")); // On s'assure d'avoir un nom de materiau pour chaque subset

			std::string str;
			iss >> str;
			if (str == "semtl")
			{
				iss >> str;
				materialName[NombreSubset - 1] = str;
			};

			
		}

		break;

		default:
			break;
		}
	}

	void ChargeurOBJ::TraiterLigneMAT(const std::string& Instr)
	{
		char leCar;
		std::istringstream iss(Instr);

		leCar = static_cast<char>(iss.get());
		switch (leCar)
		{
		case '#':		// Commentaires
			// On ne fait rien
			break;

		case 'd':   // d - Tranparence , peut aussi être Tr
		{
			leCar = static_cast<char>(iss.get()); // Oter le blanc
			float Transparency;
			iss >> Transparency;

			material[NombreMateriaux - 1].Ambient.w = Transparency;
			material[NombreMateriaux - 1].Diffuse.w = Transparency;
			material[NombreMateriaux - 1].Specular.w = Transparency;

			if (Transparency < 1.0f)
			{
				material[NombreMateriaux - 1].Transparent = true;
			}
		}
		break;

		case 'K':
			leCar = static_cast<char>(iss.get());

			if (leCar == 'a')	// Couleur ambiante
			{
				leCar = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[NombreMateriaux - 1].Ambient.x;
				iss >> material[NombreMateriaux - 1].Ambient.y;
				iss >> material[NombreMateriaux - 1].Ambient.z;
			}

			if (leCar == 'd')	// Couleur diffuse
			{
				leCar = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[NombreMateriaux - 1].Diffuse.x;
				iss >> material[NombreMateriaux - 1].Diffuse.y;
				iss >> material[NombreMateriaux - 1].Diffuse.z;
			}

			if (leCar == 's')	// Couleur speculaire
			{
				leCar = static_cast<char>(iss.get());	// blanc de trop
				iss >> material[NombreMateriaux - 1].Specular.x;
				iss >> material[NombreMateriaux - 1].Specular.y;
				iss >> material[NombreMateriaux - 1].Specular.z;
			}
			break;

		case 'm':   // mapKD
		{
			std::string str;
			iss >> str;

			if (str == "ap_Kd")
			{
				material[NombreMateriaux - 1].NomFichierTexture = cheminModele;
				iss.get();	// oter blanc

				// Nom du fichier (et chemin) Lecture «car. par car.» parce qu'il peut y avoir des blancs
				leCar = static_cast<char>(iss.get());

				while (!iss.eof())
				{
					material[NombreMateriaux - 1].NomFichierTexture += leCar;
					leCar = static_cast<char>(iss.get());
				}
			}

			if (str == "ap_d")
			{
				material[NombreMateriaux - 1].Transparent = true;
			}

		}
		break;

		case 'n':	// newmtl - Nouveau matériau
		{
			std::string str;
			iss >> str;

			if (str == "ewmtl")
			{
				leCar = static_cast<char>(iss.get());

				// Nouveau matériau
				OBJMaterial tempMat;
				material.push_back(tempMat);
				iss >> material[NombreMateriaux].NomMateriau;
				NombreMateriaux++;
			}

		}
		break;

		case 'N':     // Ns - Puissance de spécularité
		{
			leCar = static_cast<char>(iss.get());

			if (leCar == 's')
			{
				iss >> material[NombreMateriaux - 1].Puissance;
			}

		}
		break;

		case 'T':   // Tr - Tranparence , peut aussi être d
			leCar = static_cast<char>(iss.get());
			if (leCar == 'r')
			{
				leCar = static_cast<char>(iss.get());	// Oter le blanc
				float Transparency;
				iss >> Transparency;

				material[NombreMateriaux - 1].Ambient.w = Transparency;
				material[NombreMateriaux - 1].Diffuse.w = Transparency;
				material[NombreMateriaux - 1].Specular.w = Transparency;

				if (Transparency > 0.0f)
				{
					material[NombreMateriaux - 1].Transparent = true;
				}
			}
			break;

		default:
			break;
		}

	}

	int ChargeurOBJ::TrouverVertex(const OBJVertexInfo& vertex) noexcept
	{
		int index = 0;  // Pas trouvé
		bool trouve = false;

		while (index < tabVertexInfo.size() && !trouve)
		{
			if (tabVertexInfo[index].PositionIndex == vertex.PositionIndex &&
				tabVertexInfo[index].NormalIndex == vertex.NormalIndex)
			{
				trouve = true;
			}
			else
			{
				index++;
			}
		}
		if (!trouve)
		{
			index = -1;
		}

		return index;
	}

	// Serialize and save to binary
	void ChargeurOBJ::SaveToBinary(const std::string& binFilePath) const {
		std::ofstream outFile(binFilePath, std::ios::binary);
		if (!outFile) {
			throw std::runtime_error("Failed to open file for writing: " + binFilePath);
		}

		// Serialize positions
		const size_t positionCount = Position.size();
		outFile.write(reinterpret_cast<const char*>(&positionCount), sizeof(positionCount));
		outFile.write(reinterpret_cast<const char*>(Position.data()), positionCount * sizeof(XMFLOAT3));

		// Serialize texture coordinates
		const size_t coordTexCount = CoordTex.size();
		outFile.write(reinterpret_cast<const char*>(&coordTexCount), sizeof(coordTexCount));
		outFile.write(reinterpret_cast<const char*>(CoordTex.data()), coordTexCount * sizeof(XMFLOAT2));

		// Serialize normals
		const size_t normaleCount = Normale.size();
		outFile.write(reinterpret_cast<const char*>(&normaleCount), sizeof(normaleCount));
		outFile.write(reinterpret_cast<const char*>(Normale.data()), normaleCount * sizeof(XMFLOAT3));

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
			const size_t textureNameLength = mat.NomFichierTexture.size();
			outFile.write(reinterpret_cast<const char*>(&textureNameLength), sizeof(textureNameLength));
			outFile.write(mat.NomFichierTexture.data(), textureNameLength);

			const size_t materialNameLength = mat.NomMateriau.size();
			outFile.write(reinterpret_cast<const char*>(&materialNameLength), sizeof(materialNameLength));
			outFile.write(mat.NomMateriau.data(), materialNameLength);

			// Write other properties
			outFile.write(reinterpret_cast<const char*>(&mat.Ambient), sizeof(mat.Ambient));
			outFile.write(reinterpret_cast<const char*>(&mat.Diffuse), sizeof(mat.Diffuse));
			outFile.write(reinterpret_cast<const char*>(&mat.Specular), sizeof(mat.Specular));
			outFile.write(reinterpret_cast<const char*>(&mat.Puissance), sizeof(mat.Puissance));
			outFile.write(reinterpret_cast<const char*>(&mat.Transparent), sizeof(mat.Transparent));
		}

		// Serialize NombreMateriaux
		outFile.write(reinterpret_cast<const char*>(&NombreMateriaux), sizeof(NombreMateriaux));

		// Serialize other relevant fields
		outFile.write(reinterpret_cast<const char*>(&NombreSubset), sizeof(NombreSubset));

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
	bool ChargeurOBJ::LoadFromBinary(const std::string& binFilePath) {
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
		size_t coordTexCount;
		inFile.read(reinterpret_cast<char*>(&coordTexCount), sizeof(coordTexCount));
		CoordTex.resize(coordTexCount);
		inFile.read(reinterpret_cast<char*>(CoordTex.data()), coordTexCount * sizeof(XMFLOAT2));

		// Deserialize normals
		size_t normaleCount;
		inFile.read(reinterpret_cast<char*>(&normaleCount), sizeof(normaleCount));
		Normale.resize(normaleCount);
		inFile.read(reinterpret_cast<char*>(Normale.data()), normaleCount * sizeof(XMFLOAT3));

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
			mat.NomFichierTexture.resize(textureNameLength);
			inFile.read(mat.NomFichierTexture.data(), textureNameLength);

			size_t materialNameLength;
			inFile.read(reinterpret_cast<char*>(&materialNameLength), sizeof(materialNameLength));
			if (materialNameLength > 1'000) {
				throw std::runtime_error("Unrealistic material name length in binary file.");
			}
			mat.NomMateriau.resize(materialNameLength);
			inFile.read(mat.NomMateriau.data(), materialNameLength);

			// Read other properties
			inFile.read(reinterpret_cast<char*>(&mat.Ambient), sizeof(mat.Ambient));
			inFile.read(reinterpret_cast<char*>(&mat.Diffuse), sizeof(mat.Diffuse));
			inFile.read(reinterpret_cast<char*>(&mat.Specular), sizeof(mat.Specular));
			inFile.read(reinterpret_cast<char*>(&mat.Puissance), sizeof(mat.Puissance));
			inFile.read(reinterpret_cast<char*>(&mat.Transparent), sizeof(mat.Transparent));
		}

		// NombreMateriaux
		inFile.read(reinterpret_cast<char*>(&NombreMateriaux), sizeof(NombreMateriaux));

		// Deserialize other relevant fields
		inFile.read(reinterpret_cast<char*>(&NombreSubset), sizeof(NombreSubset));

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

} // namespace PM3D
