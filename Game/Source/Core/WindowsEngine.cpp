#include "stdafx.h"
#include "Core/WindowsEngine.h"

#include "Audio/AudioManager.h"
#include "Camera/CameraManager.h"
#include "Effects/PostFX/PostFXManager.h"
#include "Effects/ShaderManager.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Gameplay/ScoreManager.h"
#include "Input/InputManager.h"
#include "Light/LightManager.h"
#include "MeshObject/MeshManager.h"
#include "MeshObject/MeshRenderer.h"
#include "Particle/ParticleManager.h"
#include "PhysX/PhysXManager.h"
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
#include "Utils/Random.h"
#include "Utils/util.h"

#include <ImGui/imgui.h>

#include <memory>

#define TIMER 1
#define TIMERSYS 2

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);                // Use ImGui::GetCurrentContext()

namespace RocketRace
{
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

	WindowsEngine::WindowsEngine() : managers(std::make_unique<Managers>()) {}

	// ==================================================================================================================================================== //
	// ================================================================== INITIALISATION ================================================================== //
	// ==================================================================================================================================================== //

	HINSTANCE WindowsEngine::hAppInstance;	// handle Windows de l'instance actuelle de l'application

	void WindowsEngine::SetWindowsAppInstance(HINSTANCE hInstance) noexcept
	{
		hAppInstance = hInstance; // Stocke le handle d'instance de l'application, plusieurs fonctions spécifiques en auront besoin
	}

	bool WindowsEngine::Initialize() {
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

		ImGuiManager::GetInstance().Init();						// Initialisation de l'interface graphique

		AudioManager::GetInstance().Init();						// Initialisation du moteur audio

		PROFILE_END("INIT");

		PROFILE_BEGIN("1 FRAME");
		PROFILE_END("1 FRAME");

		previousFrameTime = std::chrono::steady_clock::now();
		LoadingScreen::GetInstance().Quit();
		RenderScene();											// Preparation de la première image

		return true;
	}

	void WindowsEngine::InitWindow()
	{
		// Initialisations de l'application;
		InitAppInstance();
		Show();

		// Initialisation de DirectInput 
		InputManager::GetInstance().Init(hAppInstance, hMainWnd);
	}

	bool WindowsEngine::InitAppInstance() noexcept
	{
		TCHAR title[MAX_LOADSTRING];					// Le texte de la barre de titre

		// Initialise les chaînes globales
		LoadString(hAppInstance, IDS_APP_TITLE, title, MAX_LOADSTRING);
		LoadString(hAppInstance, IDC_ROCKETRACE, windowClass, MAX_LOADSTRING);

		MyRegisterClass(hAppInstance); // Enregistre la classe de fenêtre
		hMainWnd = CreateWindow(windowClass, title, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, NULL, NULL, hAppInstance, NULL); // Crée la fenêtre principale

		if (!hMainWnd)
		{
			return false;
		}

		return true;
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
		wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
		wcex.hbrBackground = 0;
		wcex.lpszMenuName = 0;      // pas de menu : il pose problème en plein écran avec ImGui
		wcex.lpszClassName = windowClass;
		wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
		return RegisterClassEx(&wcex);
	}

	int WindowsEngine::Show() noexcept
	{
		ShowWindow(hMainWnd, SW_SHOWNORMAL);
		UpdateWindow(hMainWnd);

		return 0;
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RUNNING ===================================================================== //
	// ==================================================================================================================================================== //

	void WindowsEngine::Run() {
		while (isRunning)
		{
			UpdateFrame();
		}
	}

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
			if (isEarlyPresent)
				device->Present();

			ApplyPendingResize();

			UpdateScene(elapsedTime);	// On met à jour la scène
			RenderScene();				// On rend l’image sur la surface de travail (tampon d’arrière plan) 

			if (!isEarlyPresent)
				device->Present(); // Utile pendant les resize de fenêtre

			previousFrameTime = now;
			PROFILE_END("1 FRAME");
		}
	}

	void WindowsEngine::UpdateScene(float elapsedTime) {
		PROFILE("UPDATE");

		BonusMalusManager::GetInstance().Update();			// On met à jour les bonus/malus

		UpdateInputs();

		VehicleManager::GetInstance().HandleInput();
		UIManager::GetInstance().HandleInputs();

		if (gameState == GameState::Game || gameState == GameState::Countdown) {
			CameraManager::GetInstance().HandleCameras(elapsedTime);
			LightManager::GetInstance().Update();				// On met à jour les lumières
		}

		if (gameState == GameState::Game) {
			PhysXManager::GetInstance().StepPhysics();		// On simule la physique
			SpaceManager::GetInstance().Update();				// On met à jour la scène
			ParticleManager::GetInstance().Update();			// On met à jour les particules
		}

		AudioManager::GetInstance().Update();
		UIManager::GetInstance().UpdateUI();
	}

	void WindowsEngine::RenderScene() {
		PROFILE("RENDER");
		if (gameState == GameState::Loading) {
			LoadingScreen::GetInstance().Draw();
			return;
		}

		if (gameState == GameState::Game || gameState == GameState::Pause || gameState == GameState::Countdown) {

			// ===== Shadow Maps =====
			BeginRenderShadowMaps();

			for (size_t i = 0; i < lightCount; ++i)
			{
				const LightId lightId = static_cast<LightId>(i);
				MidRenderShadowMaps(lightId);
				if (!IsHeadlight(lightId) || isNight) SpaceManager::GetInstance().DrawShadowMap(lightId); // On dessine la scène
			}

			EndRenderShadowMaps();
		}

		// ===== Scene & Post FX =====
		PostFXManager::GetInstance().BeginRenderPostFX();

		if (gameState == GameState::Game || gameState == GameState::Pause || gameState == GameState::Countdown) {
			SpaceManager::GetInstance().Draw(); // On dessine la scène

			BeginRenderTransparent();
			SpaceManager::GetInstance().DrawTransparent();
			ParticleManager::GetInstance().Render(); // On dessine les particules
			EndRenderTransparent();

			PostFXManager::GetInstance().Apply(); // On applique les effets post rendu
		}

		PostFXManager::GetInstance().EndRenderPostFX();

		if (gameState == GameState::Game || gameState == GameState::Pause || gameState == GameState::Countdown) {
			// ===== UI =====
			BeginRenderMiniMap();
			UIManager::GetInstance().UpdateMiniMap();
			EndRenderMiniMap();
		}

		UIManager::GetInstance().Render(); // On dessine l'interface utilisateur
		ImGuiManager::GetInstance().Draw();
	}

	bool WindowsEngine::UpdateInputs() {
		InputManager::GetInstance().ReadKeyboardState();
		InputManager::GetInstance().ReadMouseState();
		return true;
	}

	bool WindowsEngine::ProcessMessages() noexcept
	{
		MSG msg;

		// Y-a-t'il un message Windows à traiter?
		while (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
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
		return isRunning;
	}

	//  WM_PAINT	- dessine la fenêtre principale
	//  WM_DESTROY	- génère un message d'arrêt et retourne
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
			// Évitez d'ajouter du code ici...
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
			// Ca fix le alt-tab pendant le chargement
			WindowsEngine* const engine = instance;
			if (engine && engine->GetDevice()) 
			{
				engine->GetDevice()->GetSwapChain()->GetFullscreenState(nullptr, nullptr);
			}
			break;
		}
		case WM_ENTERSIZEMOVE:
		{
			SetTimer(hWnd, TIMER, static_cast<UINT>(RESIZE_TIMER), NULL); // L'interval n'est pas respecté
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

	void WindowsEngine::BeginRenderMiniMap() {
		device->SetViewPort(static_cast<int>(device->GetHeight()/2.75f), static_cast<int>(device->GetHeight()/ 2.75f));
	}
	void WindowsEngine::EndRenderMiniMap() {
		device->SetViewPort(device->GetWidth(), device->GetHeight());
	}

	void WindowsEngine::BeginRenderTransparent() {
		device->EnableAlphaBlend();
		device->DisableDepthBuffer();
	}

	void WindowsEngine::EndRenderTransparent() {
		device->DisableAlphaBlend();
		device->EnableDepthBuffer();
	}

	void WindowsEngine::BeginRenderShadowMaps() {
		device->SetViewPort(SHADOW_MAP_SIZE, SHADOW_MAP_SIZE);
		device->DisableClipping();
	}

	void WindowsEngine::MidRenderShadowMaps(LightId lightId) {

		ID3D11DeviceContext* immediateContext = device->GetImmediateContext();
		ID3D11DepthStencilView* shadowMapDSV = device->GetShadowMapDSV(lightId);

		immediateContext->ClearDepthStencilView(shadowMapDSV, D3D11_CLEAR_DEPTH, 1.0f, 0);
		immediateContext->OMSetRenderTargets(0, nullptr, shadowMapDSV);
	}

	void WindowsEngine::EndRenderShadowMaps() {
		device->SetViewPort(device->GetWidth(), device->GetHeight());
		device->EnableClipping();
	}

	// ==================================================================================================================================================== //
	// ======================================================================= AUTRES ===================================================================== //
	// ==================================================================================================================================================== //

	void WindowsEngine::RandomResize() {
		const int screenWidth = device->GetScreenWidth();
		const int screenHeight = device->GetScreenHeight();

		// Dimensions de la fenêtre, en fraction de l'écran
		const int width = Random::Int(static_cast<int>(MIN_WIDTH * screenWidth), static_cast<int>(MAX_WIDTH * screenWidth));
		const int height = Random::Int(static_cast<int>(MIN_HEIGHT * screenHeight), static_cast<int>(MAX_HEIGHT * screenHeight));

		// Position de la fenêtre : entièrement dans l'écran
		const int posX = Random::Int(0, screenWidth - width);
		const int posY = Random::Int(0, screenHeight - height);

		SetResize(posX, posY, width, height);
	}

	void WindowsEngine::SetResize(int posX, int posY, int width, int height) noexcept {
		MoveWindow(hMainWnd, posX, posY, width, height, TRUE);
		//SendMessage(hMainWnd, WM_TIMER, TIMER, 0);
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

	WindowsEngine::~WindowsEngine()
	{
		// Un swap chain relâché en plein écran n'est jamais détruit et garde le device en vie (doc DXGI).
		// À faire ici, avant la destruction des managers
		if (device) {
			device->GetSwapChain()->SetFullscreenState(FALSE, nullptr);
		}
	}
} // namespace RocketRace

