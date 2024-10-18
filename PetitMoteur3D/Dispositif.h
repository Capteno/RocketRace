#pragma once

namespace PM3D
{
	// Constantes pour mode fenêtré ou plein écran 
	enum CDS_MODE
	{
		CDS_FENETRE,
		CDS_PLEIN_ECRAN
	};
	// 
	// Classe : CDispositif 
	// 
	// BUT : Classe servant à construire un objet Dispositif 
	// qui implantera les aspects "génériques" du dispositif de 
	// rendu 
	// 
	class CDispositif
	{
	public:
		virtual ~CDispositif() = default;
		virtual void Present()
		{
			PresentSpecific();
		};
		virtual void PresentSpecific() = 0;

		uint32_t GetLargeur() const { return largeurEcran; }
		uint32_t GetHauteur() const { return hauteurEcran; }

		uint32_t GetLargeurClient() const { return largeur; }
		uint32_t GetHauteurClient() const { return hauteur; }

	protected:
		uint32_t largeurEcran;
		uint32_t hauteurEcran;

		uint32_t largeur;
		uint32_t hauteur;

	};
} // namespace PM3D