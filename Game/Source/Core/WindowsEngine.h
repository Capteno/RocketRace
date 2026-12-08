#pragma once

#include "Audio/AudioManager.h"
#include "Camera/CameraManager.h"
#include "Device/DeviceD3D11.h"
#include "Effects/PostFX/PostFXManager.h"
#include "Effects/ShaderManager.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Input/InputManager.h"
#include "Light/LightId.h"
#include "Light/LightManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/MeshRenderer.h"
#include "Particle/ParticleManager.h"
#include "PhysX/PhysXManager.h"
#include "Render/Texture/TextureManager.h"
#include "Resources/OBJLoaderManager.h"
#include "Space/PlanetManager.h"
#include "Space/SpaceManager.h"
#include "UI/ImGuiManager.h"
#include "UI/LoadingScreen.h"
#include "UI/UIManager.h"
#include "Utils/Chronometer.h"
#include "Utils/Clock.h"
#include "Utils/Profiler.h"
#include "Utils/Singleton.h"

#include <cstdint>
#include <memory>
#include <random>

namespace RocketRace
{
	#define MAX_LOADSTRING 100

	enum GameState { TITLESCREEN, COUNTDOWN, GAME, PAUSE, ENDSCREEN, LOADING };

	// Le moteur : fenêtre Windows, boucle de jeu, et propriétaire de tous les managers.
	// Variable locale de WinMain : les managers sont construits dans l'ordre de leur déclaration
	// et détruits dans l'ordre inverse, avant la fin de main.
	class WindowsEngine final : public Singleton<WindowsEngine>
	{
	public:
		void SetWindowsAppInstance(HINSTANCE hInstance) noexcept;
		bool Initialize();
		void Run();
		~WindowsEngine();

		DeviceD3D11* GetDevice() const noexcept { return pDevice.get(); }
		HWND GetHWND() const noexcept { return hMainWnd; }

		GameState GetGameState() const noexcept { return gameState; }
		void SetGameState(GameState _gameState) noexcept { gameState = _gameState; }

		void SetIsNight(bool _isNight) noexcept { isNight = _isNight; }
		bool GetIsNight() noexcept { return isNight; }

		void SaveScore(float score);
		float GetBestScore() noexcept { return bestScore; }

		void Quit() noexcept { bLoop = false; }

		bool GetFullScreenState() {
			BOOL b;
			pDevice->GetSwapChain()->GetFullscreenState(&b, nullptr);
			return b;
		}
		void ChangeFullScreen() {
			BOOL b;
			pDevice->GetSwapChain()->GetFullscreenState(&b, nullptr);
			pDevice->GetSwapChain()->SetFullscreenState(!b, nullptr);
		}

		bool HasFocus() const noexcept { return windowHasFocus; }
		void SetFocus(bool focus) noexcept { windowHasFocus = focus; }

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
		void UpdateFrame(bool earlyPresent = true);
		void Animation(bool earlyPresent = true);
		void UpdateScene(float ElapsedTime);
		void RenderScene();
		bool UpdateInputs();

		void BeginRenderShadowMaps();
		void MidRenderShadowMaps(LightId lightId);
		void EndRenderShadowMaps();

		void BeginRenderMiniMap();
		void EndRenderMiniMap();

		void BeginRenderTransparent();
		void EndRenderTransparent();

		void ReadScore();
		void InitRandom();

		static HINSTANCE hAppInstance;			// handle Windows de l'instance actuelle de l'application
		HACCEL hAccelTable = nullptr;			// handle Windows de la table des accélérateurs
		HWND hMainWnd = nullptr;				// handle Windows de la fenêtre principale
		TCHAR szWindowClass[MAX_LOADSTRING]{};	// le nom de la classe de fenêtre principale
		bool windowHasFocus = true;

		Clock m_Clock;
		int64_t NextTime = 0;					//
		int64_t PreviousCounterTime = 0;		//	Variables pour le temps de l’animation

		GameState gameState = TITLESCREEN;
		bool bLoop = true;
		float bestScore = 0;
		bool isNight = false;

		std::random_device rd;
		std::mt19937 gen;
		std::uniform_int_distribution<> disPosX;
		std::uniform_int_distribution<> disPosY;
		std::uniform_int_distribution<> disWidth;
		std::uniform_int_distribution<> disHeight;

		std::unique_ptr<DeviceD3D11> pDevice;	// Le dispositif de rendu : déclaré avant les managers, détruit après eux

		// Les managers, accessibles partout via X::GetInstance().
		// Construits dans cet ordre, détruits dans l'ordre inverse : un manager peut utiliser ceux déclarés avant lui.
		Profiler			profiler;
		Chronometer			chronometer;
		InputManager		inputManager;
		AudioManager		audioManager;
		PhysXManager		physXManager;
		TextureManager		textureManager;
		MeshManager			meshManager;
		ShaderManager		shaderManager;
		OBJLoaderManager	objLoaderManager;
		CameraManager		cameraManager;
		LightManager		lightManager;
		MeshRenderer		meshRenderer;
		VehicleManager		vehicleManager;
		PlanetManager		planetManager;
		SpaceManager		spaceManager;
		ParticleManager		particleManager;
		BonusMalusManager	bonusMalusManager;
		PostFXManager		postFXManager;
		UIManager			uiManager;
		LoadingScreen		loadingScreen;
		ImGuiManager		imGuiManager;
	};

} // namespace RocketRace
