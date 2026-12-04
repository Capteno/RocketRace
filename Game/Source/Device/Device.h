#pragma once

namespace RocketRace
{
	// Constantes pour mode fenêtré ou plein écran 
	enum CDS_MODE
	{
		CDS_WINDOWED,
		CDS_FULL_SCREEN
	};
	// 
	// Classe : CDispositif 
	// 
	// BUT : Classe servant à construire un objet Dispositif 
	// qui implantera les aspects "génériques" du dispositif de 
	// rendu 
	// 
	class Device
	{
	public:
		virtual ~Device() = default;
		virtual void Present()
		{
			PresentSpecific();
		};
		virtual void PresentSpecific() = 0;

		uint32_t GetWidth() const noexcept { return widthWindow; }
		uint32_t GetHeight() const noexcept { return heightWindow; }

		uint32_t GetScreenWidth() const noexcept { return widthScreen; }
		uint32_t GetScreenHeight() const noexcept { return heightScreen; }

	protected:
		uint32_t widthScreen = 0;
		uint32_t heightScreen = 0;

		uint32_t widthWindow = 0;
		uint32_t heightWindow = 0;
	};
} // namespace RocketRace