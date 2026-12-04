#pragma once

#include "Core/Moteur.h"
#include "Dispositif/Dispositif.h"
#include "Dispositif/DispositifD3D11.h"
#include "Light/TypeLight.h"
#include "Utils/Horloge.h"

#include <memory>
#include <random>

namespace PM3D
{
	#define MAX_LOADSTRING 100

	class MoteurWindows final : public Moteur<MoteurWindows, DispositifD3D11>
	{
	public:
		bool GetFullScreenState() {
			BOOL b;
			pDispositif->GetSwapChain()->GetFullscreenState(&b, nullptr);
			return b;
		}
		void SetWindowsAppInstance(HINSTANCE hInstance) noexcept;
		HWND GetHWND() noexcept {return hMainWnd; }
		void Quit() noexcept { bBoucle = false; }
		void ChangeFullScreen() {
			BOOL b;
			pDispositif->GetSwapChain()->GetFullscreenState(&b, nullptr);
			pDispositif->GetSwapChain()->SetFullscreenState(!b, nullptr);
		}

	private:
		bool InitAppInstance() noexcept;
		ATOM MyRegisterClass(HINSTANCE hInstance) noexcept;
		int Show() noexcept;
		// Les fonctions spécifiques
		virtual int InitialisationsSpecific() override;
		virtual bool RunSpecific() noexcept override;
		virtual int64_t GetTimeSpecific() const noexcept override;
		virtual float GetTimeIntervalsInSec(int64_t start,
			int64_t stop) const noexcept override;
		virtual std::unique_ptr<DispositifD3D11> CreationDispositifSpecific(const CDS_MODE cdsMode) override;

		// Fonctions "Callback" -- Doivent être statiques
		static LRESULT CALLBACK	WndProc(HWND, UINT, WPARAM, LPARAM);
		static INT_PTR CALLBACK	About(HWND, UINT, WPARAM, LPARAM) noexcept;

		HACCEL hAccelTable = nullptr;			// handle Windows de la table des accélérateurs
		static HINSTANCE hAppInstance;			// handle Windows de l'instance actuelle de l'application
		HWND hMainWnd = nullptr;				// handle Windows de la fenêtre principale
		TCHAR szWindowClass[MAX_LOADSTRING]{};	// le nom de la classe de fenêtre principale
		Horloge m_Horloge;

	protected:
		virtual void BeginRenderSceneSpecific() override;
		virtual void EndRenderSceneSpecific() noexcept override;

		virtual void BeginRenderShadowMaps() override;
		virtual void MidRenderShadowMaps(STypeLight::Enum typeLight) override;
		virtual void EndRenderShadowMaps() override;

		virtual void BeginRenderMiniMap() override;
		virtual void EndRenderMiniMap() override;

		virtual void BeginRenderTransparent() override;
		virtual void EndRenderTransparent() override;

	private:
		bool windowHasFocus = true;

		std::random_device rd;
		std::mt19937 gen;
		std::uniform_int_distribution<> disPosX;
		std::uniform_int_distribution<> disPosY;
		std::uniform_int_distribution<> disWidth;
		std::uniform_int_distribution<> disHeight;

	public:
		bool HasFocus() const noexcept { return windowHasFocus;}
		void SetFocus(bool focus) noexcept { windowHasFocus = focus; }

		void RandomResize();
		void SetResize(int posX, int posY, int width, int height) noexcept;
		void InitRandom();

	};

} // namespace PM3D
