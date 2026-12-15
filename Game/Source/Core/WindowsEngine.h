#pragma once

#include "Device/DeviceD3D11.h"
#include "Gameplay/GameState.h"
#include "Utils/Singleton.h"

#include <chrono>
#include <cstdint>
#include <memory>

namespace RocketRace
{
	constexpr int MAX_LOADSTRING = 100;

	// Le moteur : fenêtre Windows, boucle de jeu, et propriétaire de tous les managers.
	// Variable locale de WinMain : les managers sont construits dans l'ordre de leur déclaration
	// et détruits dans l'ordre inverse, avant la fin de main.
	class WindowsEngine final : public Singleton<WindowsEngine>
	{
	private:
		// ===== Fenêtre =====
		static HINSTANCE hAppInstance;			// handle Windows de l'instance actuelle de l'application
		HWND hMainWnd = nullptr;				// handle Windows de la fenêtre principale
		TCHAR windowClass[MAX_LOADSTRING]{};	// le nom de la classe de fenêtre principale
		bool hasWindowFocus = true;

		// Taille reçue par WM_SIZE, appliquée au début de l'image suivante
		uint32_t pendingWidth = 0;
		uint32_t pendingHeight = 0;

		// ===== Boucle de jeu =====
		std::chrono::steady_clock::time_point previousFrameTime;	// début de la dernière image affichée
		GameState gameState = GameState::TitleScreen;
		bool isRunning = true;

		// ===== Ressources =====
		std::unique_ptr<DeviceD3D11> device;	// Le dispositif de rendu : déclaré avant les managers, détruit après eux

		// Tous les managers, définis dans WindowsEngine.cpp (pimpl) : ce fichier n'a pas à inclure leurs en-têtes.
		// Déclaré après device, donc détruit avant lui.
		struct Managers;
		std::unique_ptr<Managers> managers;

		// ===== Fenêtre Windows =====
		void InitWindow();
		void InitAppInstance();
		ATOM MyRegisterClass(HINSTANCE hInstance) noexcept;
		void Show() noexcept;
		void ProcessMessages() noexcept;
		static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);	// Callback : doit être statique
		void ApplyPendingResize();

		// ===== Boucle de jeu =====
		void UpdateFrame(bool isEarlyPresent = true);
		void Animation(bool isEarlyPresent = true);
		void UpdateScene(float elapsedTime);
		void UpdateInputs();

	public:
		// ===== Cycle de vie =====
		WindowsEngine();
		~WindowsEngine();

		void SetWindowsAppInstance(HINSTANCE hInstance) noexcept;
		void Initialize();
		void Run();
		void Quit() noexcept { isRunning = false; }

		// ===== Accesseurs =====
		DeviceD3D11* GetDevice() const noexcept { return device.get(); }
		HWND GetHWND() const noexcept { return hMainWnd; }

		GameState GetGameState() const noexcept { return gameState; }
		void SetGameState(GameState value) noexcept { gameState = value; }

		bool HasFocus() const noexcept { return hasWindowFocus; }
		void SetFocus(bool value) noexcept { hasWindowFocus = value; }

		// ===== Fenêtre =====
		void SetResize(int posX, int posY, int width, int height) noexcept;

		// ===== Plein écran =====
		bool IsFullScreen()
		{
			BOOL b;
			device->GetSwapChain()->GetFullscreenState(&b, nullptr);
			return b;
		}

		void ChangeFullScreen()
		{
			BOOL b;
			device->GetSwapChain()->GetFullscreenState(&b, nullptr);
			device->GetSwapChain()->SetFullscreenState(!b, nullptr);
		}
	};

} // namespace RocketRace
