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

		uint32_t GetLargeur() const noexcept { return widthWindow; }
		uint32_t GetHauteur() const noexcept { return heightWindow; }

		uint32_t GetLargeurEcran() const noexcept { return widthScreen; }
		uint32_t GetHauteurEcran() const noexcept { return heightScreen; }

	protected:
		uint32_t widthScreen = 0;
		uint32_t heightScreen = 0;

		uint32_t widthWindow = 0;
		uint32_t heightWindow = 0;
	};
} // namespace PM3D