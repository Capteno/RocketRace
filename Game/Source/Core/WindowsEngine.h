#pragma once

#include "Device/DeviceD3D11.h"
#include "Gameplay/GameState.h"
#include "Light/LightId.h"
#include "Utils/Singleton.h"

#include <chrono>
#include <cstdint>
#include <memory>

namespace RocketRace
{
	#define MAX_LOADSTRING 100

	// Le moteur : fenêtre Windows, boucle de jeu, et propriétaire de tous les managers.
	// Variable locale de WinMain : les managers sont construits dans l'ordre de leur déclaration
	// et détruits dans l'ordre inverse, avant la fin de main.
	class WindowsEngine final : public Singleton<WindowsEngine>
	{
	public:
		WindowsEngine();
		~WindowsEngine();

		void SetWindowsAppInstance(HINSTANCE hInstance) noexcept;
		bool Initialize();
		void Run();

		DeviceD3D11* GetDevice() const noexcept { return device.get(); }
		HWND GetHWND() const noexcept { return hMainWnd; }

		GameState GetGameState() const noexcept { return gameState; }
		void SetGameState(GameState value) noexcept { gameState = value; }

		void SetNight(bool value) noexcept { isNight = value; }
		bool IsNight() noexcept { return isNight; }

		void Quit() noexcept { isRunning = false; }

		bool IsFullScreen() {
			BOOL b;
			device->GetSwapChain()->GetFullscreenState(&b, nullptr);
			return b;
		}
		void ChangeFullScreen() {
			BOOL b;
			device->GetSwapChain()->GetFullscreenState(&b, nullptr);
			device->GetSwapChain()->SetFullscreenState(!b, nullptr);
		}

		bool HasFocus() const noexcept { return hasWindowFocus; }
		void SetFocus(bool value) noexcept { hasWindowFocus = value; }

		void RandomResize();
		void SetResize(int posX, int posY, int width, int height) noexcept;

	private:
		void ApplyPendingResize();

		uint32_t pendingWidth = 0;
		uint32_t pendingHeight = 0;

		// Fenêtre Windows
		void InitWindow();
		bool InitAppInstance() noexcept;
		ATOM MyRegisterClass(HINSTANCE hInstance) noexcept;
		int Show() noexcept;
		bool ProcessMessages() noexcept;
		static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);	// Callback : doit être statique

		// Boucle de jeu
		void UpdateFrame(bool isEarlyPresent = true);
		void Animation(bool isEarlyPresent = true);
		void UpdateScene(float elapsedTime);
		void RenderScene();
		bool UpdateInputs();

		void BeginRenderShadowMaps();
		void MidRenderShadowMaps(LightId lightId);
		void EndRenderShadowMaps();

		void BeginRenderMiniMap();
		void EndRenderMiniMap();

		void BeginRenderTransparent();
		void EndRenderTransparent();

		static HINSTANCE hAppInstance;			// handle Windows de l'instance actuelle de l'application
		HWND hMainWnd = nullptr;				// handle Windows de la fenêtre principale
		TCHAR windowClass[MAX_LOADSTRING]{};	// le nom de la classe de fenêtre principale
		bool hasWindowFocus = true;

		std::chrono::steady_clock::time_point previousFrameTime;	// début de la dernière image affichée

		GameState gameState = GameState::TitleScreen;
		bool isRunning = true;
		bool isNight = false;

		std::unique_ptr<DeviceD3D11> device;	// Le dispositif de rendu : déclaré avant les managers, détruit après eux

		// Tous les managers, définis dans WindowsEngine.cpp (pimpl) : ce fichier n'a pas à inclure leurs en-têtes.
		// Déclaré après device, donc détruit avant lui.
		struct Managers;
		std::unique_ptr<Managers> managers;
	};

} // namespace RocketRace
