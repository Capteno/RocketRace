#pragma once

namespace PM3D
{

	enum INFODISPO_TYPE
	{
		ADAPTATEUR_COURANT
	};

	class InfoDispositif
	{
	public:

		InfoDispositif(int NoAdaptateur);

		InfoDispositif(DXGI_MODE_DESC modeDesc);

		bool EstValide() const noexcept { return valide; }
		int GetLargeur() const noexcept { return largeur; }
		int GetHauteur() const noexcept { return hauteur; }
		int GetMemoire() const noexcept { return memoire; }
		const wchar_t* GetNomCarte() const noexcept { return nomcarte; }
		void GetDesc(DXGI_MODE_DESC& modeDesc) noexcept { modeDesc = mode; }

	private:
		bool valide = false;
		int largeur = 0;
		int hauteur = 0;
		int memoire = 0;
		wchar_t nomcarte[100]{};

		DXGI_MODE_DESC mode{};

	};
}
