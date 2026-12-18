#include "stdafx.h"
#include "Core/WindowsEngine.h"

#include "Audio/AudioManager.h"
#include "Camera/CameraManager.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Gameplay/ScoreManager.h"
#include "Input/InputManager.h"
#include "Light/LightManager.h"
#include "Particle/ParticleManager.h"
#include "PhysX/PhysXManager.h"
#include "Render/FrameRenderer.h"
#include "Render/MeshManager.h"
#include "Render/MeshRenderer.h"
#include "Render/PostFX/PostFXManager.h"
#include "Render/ShaderManager.h"
#include "Render/Texture/TextureManager.h"
#include "resource.h"
#include "Space/PlanetManager.h"
#include "Space/SpaceManager.h"
#include "UI/ImGuiManager.h"
#include "UI/LoadingScreen.h"
#include "UI/UIManager.h"
#include "Utils/Chronometer.h"
#include "Utils/Constants.h"
#include "Utils/Profiler.h"

#include <ImGui/imgui.h>

#include <memory>
#include <system_error>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace RocketRace
{
	namespace
	{
		constexpr UINT_PTR TIMER = 1;		// fait avancer les images pendant un redimensionnement à la souris
	}

	// Construits dans cet ordre, détruits dans l'ordre inverse : un manager peut utiliser ceux déclarés avant lui.
	// Chacun s'enregistre dans son Singleton : le reste du code y accède par X::GetInstance().
	struct WindowsEngine::Managers
	{
		Profiler			profiler;
		Chronometer			chronometer;
		ScoreManager		scoreManager;
		InputManager		inputManager;
		AudioManager		audioManager;
		PhysXManager		physXManager;
		TextureManager		textureManager;
		MeshManager			meshManager;
		ShaderManager		shaderManager;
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

	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	WindowsEngine::WindowsEngine() : managers(std::make_unique<Managers>()) {}

	WindowsEngine::~WindowsEngine()
	{
		// Un swap chain relâché en plein écran n'est jamais détruit et garde le device en vie (doc DXGI).
		// À faire ici, avant la destruction des managers
		if (device) {
			device->GetSwapChain()->SetFullscreenState(FALSE, nullptr);
		}
	}

	HINSTANCE WindowsEngine::hAppInstance;	// handle Windows de l'instance actuelle de l'application

	void WindowsEngine::SetWindowsAppInstance(HINSTANCE hInstance) noexcept
	{
		hAppInstance = hInstance; // Stocke le handle d'instance de l'application, plusieurs fonctions spécifiques en auront besoin
	}

	void WindowsEngine::Initialize() {
		PROFILE_BEGIN("INIT");

		InitWindow();											// Fenêtre et DirectInput

		device = std::make_unique<DeviceD3D11>(DisplayMode::FullScreen, hMainWnd);	// Initialisation du dispositif de rendu
		pendingWidth = pendingHeight = 0;

		LoadingScreen::GetInstance().Init();

		device->Present();
		ScoreManager::GetInstance().Load();

		PhysXManager::GetInstance().InitPhysics();			// Initialisation de PhysX

		PostFXManager::GetInstance().Init();
		MeshRenderer::GetInstance().Init();

		VehicleManager::GetInstance().Init();					// Initialisation du véhicule
		SpaceManager::GetInstance().Init();						// Initialisation de l'ensemble de l'espace (la scene)

		CameraManager::GetInstance().Init();					// Initialisation de la caméra
		LightManager::GetInstance().Init();						// Initialisation des lumières

		ParticleManager::GetInstance().Init();					// Initialisation des systemes de particules
		UIManager::GetInstance().Init();						// Initialisation de l'interface utilisateur

		BonusMalusManager::GetInstance().Init();				// Initialisation des bonus/malus

#ifdef _DEBUG
		ImGuiManager::GetInstance().Init();						// Fenêtre de debug ImGui, absente en Release
#endif

		AudioManager::GetInstance().Init();						// Initialisation du moteur audio

		PROFILE_END("INIT");

		PROFILE_BEGIN("1 FRAME");
		PROFILE_END("1 FRAME");

		previousFrameTime = std::chrono::steady_clock::now();
		LoadingScreen::GetInstance().Quit();
		FrameRenderer::Render(gameState);	// Preparation de la première image
	}

	void WindowsEngine::Run() {
		while (isRunning)
		{
			UpdateFrame();
		}
	}

	// ==================================================================================================================================================== //
	// ===================================================================== FENÊTRE ====================================================================== //
	// ==================================================================================================================================================== //

	void WindowsEngine::InitWindow()
	{
		// Initialisation de l'application
		InitAppInstance();
		Show();

		// Initialisation de DirectInput
		InputManager::GetInstance().Init(hAppInstance, hMainWnd);
	}

	void WindowsEngine::InitAppInstance()
	{
		TCHAR title[MAX_LOADSTRING];					// Le texte de la barre de titre

		// Initialise les chaînes globales
		LoadString(hAppInstance, IDS_APP_TITLE, title, MAX_LOADSTRING);
		LoadString(hAppInstance, IDC_ROCKETRACE, windowClass, MAX_LOADSTRING);

		MyRegisterClass(hAppInstance); // Enregistre la classe de fenêtre
		hMainWnd = CreateWindow(windowClass, title, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hAppInstance, nullptr); // Crée la fenêtre principale

		if (!hMainWnd) {
			throw std::system_error(static_cast<int>(GetLastError()), std::system_category(), "CreateWindow");
		}
	}

	ATOM WindowsEngine::MyRegisterClass(HINSTANCE hInstance) noexcept
	{
		WNDCLASSEX wcex;

		wcex.cbSize = sizeof(WNDCLASSEX);

		wcex.style = CS_HREDRAW | CS_VREDRAW;
		wcex.lpfnWndProc = &WndProc;
		wcex.cbClsExtra = 0;
		wcex.cbWndExtra = 0;
		wcex.hInstance = hInstance;
		wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ROCKETRACE));
		wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
		wcex.hbrBackground = 0;
		wcex.lpszMenuName = 0;      // pas de menu : il pose problème en plein écran avec ImGui
		wcex.lpszClassName = windowClass;
		wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
		return RegisterClassEx(&wcex);
	}

	void WindowsEngine::Show() noexcept
	{
		ShowWindow(hMainWnd, SW_SHOWNORMAL);
		UpdateWindow(hMainWnd);
	}

	void WindowsEngine::ProcessMessages() noexcept
	{
		MSG msg;

		// Y-a-t'il un message Windows à traiter?
		while (::PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			// Est-ce un message de fermeture ?
			if (msg.message == WM_QUIT)
			{
				isRunning = false;
			}

			// distribuer le message
			::TranslateMessage(&msg);
			::DispatchMessage(&msg);
		}
	}

	// Procédure de fenêtre : callback Windows, donc statique
	LRESULT CALLBACK WindowsEngine::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		PAINTSTRUCT ps;
		HDC hdc;

		if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam)) {
			return true;
		}

		switch (message)
		{
		case WM_PAINT:
			hdc = BeginPaint(hWnd, &ps);
			EndPaint(hWnd, &ps);
			break;

		case WM_DESTROY:
			PostQuitMessage(0);
			break;

		case WM_ERASEBKGND:
			break;

		case WM_SETFOCUS:
		{
			WindowsEngine* const engine = instance;	// nullptr si le moteur est déjà détruit (ex. MessageBox d'erreur de WinMain)
			if (engine && !engine->HasFocus()) {
				InputManager::GetInstance().Acquire();
				engine->SetFocus(true);
			}

			return DefWindowProc(hWnd, message, wParam, lParam);
		}

		case WM_KILLFOCUS:
		{
			WindowsEngine* const engine = instance;
			if (engine && engine->HasFocus()) {
				engine->SetFocus(false);
			}
			break;
		}

		case WM_ACTIVATEAPP:
		{
			// Corrige l'alt-tab pendant le chargement
			WindowsEngine* const engine = instance;
			if (engine && engine->GetDevice())
			{
				engine->GetDevice()->GetSwapChain()->GetFullscreenState(nullptr, nullptr);
			}
			break;
		}

		case WM_ENTERSIZEMOVE:
		{
			SetTimer(hWnd, TIMER, static_cast<UINT>(RESIZE_TIMER), nullptr); // L'interval n'est pas respecté
			break;
		}

		case WM_EXITSIZEMOVE:
		{
			KillTimer(hWnd, TIMER);
			break;
		}

		case WM_TIMER:
		{
			WindowsEngine* engine = instance;
			if (wParam == TIMER && engine)
			{
				engine->UpdateFrame(false);
			}
			break;
		}

		case WM_SIZE:
		{
			WindowsEngine* engine = instance;
			if (engine && wParam != SIZE_MINIMIZED) {
				engine->pendingWidth = LOWORD(lParam);
				engine->pendingHeight = HIWORD(lParam);
			}
			return 0;
		}

		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
		}
		return 0;
	}

	void WindowsEngine::SetResize(int posX, int posY, int width, int height) noexcept {
		MoveWindow(hMainWnd, posX, posY, width, height, TRUE);
	}

	void WindowsEngine::ApplyPendingResize()
	{
		if (pendingWidth == 0 || pendingHeight == 0) return;

		if (pendingWidth == device->GetWidth() && pendingHeight == device->GetHeight()) return;

		device->UpdateSize(pendingWidth, pendingHeight);
		PostFXManager::GetInstance().UpdateSize(pendingWidth, pendingHeight);
		CameraManager::GetInstance().UpdateSize(pendingWidth, pendingHeight);
		UIManager::GetInstance().UpdateSize(pendingWidth, pendingHeight);
	}

	// ==================================================================================================================================================== //
	// ================================================================== BOUCLE DE JEU =================================================================== //
	// ==================================================================================================================================================== //

	void WindowsEngine::UpdateFrame(bool isEarlyPresent) {
		ProcessMessages(); // Conditions d'arrêt, interface, messages Windows

		if (isRunning) {
			Animation(isEarlyPresent);
		}
	}

	void WindowsEngine::Animation(bool isEarlyPresent) {
		const auto now = std::chrono::steady_clock::now();
		const float elapsedTime = std::chrono::duration<float>(now - previousFrameTime).count();	// en secondes, comme FRAME_INTERVAL

		if (elapsedTime > FRAME_INTERVAL || !isEarlyPresent) {
			PROFILE_BEGIN("1 FRAME");
			if (isEarlyPresent) {
				device->Present();
			}

			ApplyPendingResize();

			UpdateScene(elapsedTime);	// On met à jour la scène
			FrameRenderer::Render(gameState);				// On rend l’image sur la surface de travail (tampon d’arrière plan)

			if (!isEarlyPresent) {
				device->Present(); // Utile pendant les resize de fenêtre
			}

			previousFrameTime = now;
			PROFILE_END("1 FRAME");
		}
	}

	void WindowsEngine::UpdateScene(float elapsedTime) {
		PROFILE("UPDATE");

		// Pas en pause : les durées des bonus/malus sont comptées en images. Toujours actif sur l'écran de fin,
		// sinon un Resize en cours y laisserait l'interface cachée.
		if (gameState != GameState::Pause) {
			BonusMalusManager::GetInstance().Update();
		}

		UpdateInputs();

		UIManager::GetInstance().HandleInputs();

		if (gameState == GameState::Game || gameState == GameState::Countdown) {
			CameraManager::GetInstance().HandleCameras(elapsedTime);
			LightManager::GetInstance().Update();				// On met à jour les lumières
		}

		if (gameState == GameState::Game) {
			VehicleManager::GetInstance().HandleInput();
			PhysXManager::GetInstance().StepPhysics();		// On simule la physique
			SpaceManager::GetInstance().Update();				// On met à jour la scène
			ParticleManager::GetInstance().Update();			// On met à jour les particules
		}

		AudioManager::GetInstance().Update();
		UIManager::GetInstance().UpdateUI();
	}

	void WindowsEngine::UpdateInputs() {
		InputManager::GetInstance().ReadKeyboardState();
		InputManager::GetInstance().ReadMouseState();
	}
} // namespace RocketRace
