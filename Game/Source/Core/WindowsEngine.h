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

	enum class GameState { TitleScreen, Countdown, Game, Pause, EndScreen, Loading };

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

		DeviceD3D11* GetDevice() const noexcept { return device.get(); }
		HWND GetHWND() const noexcept { return hMainWnd; }

		GameState GetGameState() const noexcept { return gameState; }
		void SetGameState(GameState value) noexcept { gameState = value; }

		void SetNight(bool value) noexcept { isNight = value; }
		bool IsNight() noexcept { return isNight; }

		void SaveScore(float score);
		float GetBestScore() noexcept { return bestScore; }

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

		void ReadScore();
		void InitRandom();

		static HINSTANCE hAppInstance;			// handle Windows de l'instance actuelle de l'application
		HACCEL hAccelTable = nullptr;			// handle Windows de la table des accélérateurs
		HWND hMainWnd = nullptr;				// handle Windows de la fenêtre principale
		TCHAR windowClass[MAX_LOADSTRING]{};	// le nom de la classe de fenêtre principale
		bool hasWindowFocus = true;

		Clock clock;
		int64_t nextTime = 0;					//
		int64_t previousCounterTime = 0;		//	Variables pour le temps de l’animation

		GameState gameState = GameState::TitleScreen;
		bool isRunning = true;
		float bestScore = 0;
		bool isNight = false;

		std::random_device rd;
		std::mt19937 gen;
		std::uniform_int_distribution<> disPosX;
		std::uniform_int_distribution<> disPosY;
		std::uniform_int_distribution<> disWidth;
		std::uniform_int_distribution<> disHeight;

		std::unique_ptr<DeviceD3D11> device;	// Le dispositif de rendu : déclaré avant les managers, détruit après eux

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
