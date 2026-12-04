#pragma once

#include <string>
#include <vector>

namespace PM3D
{
	class ParametresChargement {
	public:
		ParametresChargement() noexcept
		{
			bInverserCulling = true;
			bMainGauche = false;
		}

		ParametresChargement(std::string _NomFichier, std::string _NomChemin)
			: NomFichier(_NomFichier), NomChemin(_NomChemin)
		{
			bInverserCulling = true;
			bMainGauche = false;
		}

		ParametresChargement(std::string _NomFichier, std::string _NomChemin, bool _bInverserCulling, bool _bMainGauche)
			: NomFichier(_NomFichier), NomChemin(_NomChemin), bInverserCulling(_bInverserCulling), bMainGauche(_bMainGauche)
		{
		}

		std::string NomFichier;
		std::string NomChemin;
		bool bInverserCulling;
		bool bMainGauche;
	};
	class IChargeur {
	public:
		virtual ~IChargeur() = default;
		virtual void Chargement(const ParametresChargement& param, bool isPhysX=false) = 0;
		virtual size_t GetNombreSommets() const = 0;
		virtual size_t GetNombreIndex() const = 0;
		virtual const void* GetIndexData() const = 0;
		virtual int GetNombreSubset() const = 0;
		virtual size_t GetNombreMaterial() const = 0;
		virtual void GetMaterial(int _i,
			std::string& _NomFichierTexture,
			std::string& _NomMateriau,
			DirectX::XMFLOAT4& _Ambient,
			DirectX::XMFLOAT4& _Diffuse,
			DirectX::XMFLOAT4& _Specular,
			float& _Puissance) const = 0;
		virtual const std::string& GetMaterialName(int i) const = 0;
		virtual void CopieSubsetIndex(std::vector<int>& dest) const = 0;
		virtual const DirectX::XMFLOAT3& GetPosition(size_t NoSommet) const = 0;
		virtual const DirectX::XMFLOAT2& GetCoordTex(size_t NoSommet) const = 0;
		virtual const DirectX::XMFLOAT3& GetNormale(size_t NoSommet) const = 0;
	};
} // namespace PM3D 