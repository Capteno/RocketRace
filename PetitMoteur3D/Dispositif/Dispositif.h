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
	class Dispositif
	{
	public:
		virtual ~Dispositif() = default;
		virtual void Present()
		{
			PresentSpecific();
		};
		virtual void PresentSpecific() = 0;

		uint32_t GetLargeur() const { return widthWindow; }
		uint32_t GetHauteur() const { return heightWindow; }

		uint32_t GetLargeurEcran() const { return widthScreen; }
		uint32_t GetHauteurEcran() const { return heightScreen; }

	protected:
		uint32_t widthScreen;
		uint32_t heightScreen;

		uint32_t widthWindow;
		uint32_t heightWindow;
	};
} // namespace PM3D