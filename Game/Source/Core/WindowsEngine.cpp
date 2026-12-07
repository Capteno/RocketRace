#include "stdafx.h"
#include "Core/WindowsEngine.h"

#include "Resources/resource.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <ImGui/imgui.h>

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <memory>
#include <random>

#define TIMER 1
#define TIMERSYS 2

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);                // Use ImGui::GetCurrentContext()

namespace RocketRace
{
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
		std::srand(static_cast<unsigned>(std::time(0)));			// Pour générer des nombres aléatoires

		InitWindow();											// Fenêtre et DirectInput
		
		pDevice = std::make_unique<DeviceD3D11>(CDS_FULL_SCREEN, hMainWnd);	// Initialisation du dispositif de rendu
		pendingWidth = pendingHeight = 0;

		InitRandom();

		LoadingScreen::GetInstance().Init();

		pDevice->Present();
		ReadScore();

		OBJLoaderManager::GetInstance().InitLoaders();			// Initialisation de tous les chargeurs OBJ redondant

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

		NextTime = m_Clock.GetTimeCount();						// Initialisation du temps de l'animation
		PreviousCounterTime = NextTime;							// Initialisation du temps de l'animation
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
		TCHAR szTitle[MAX_LOADSTRING];					// Le texte de la barre de titre

		// Initialise les chaînes globales
		LoadString(hAppInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
		LoadString(hAppInstance, IDC_ROCKETRACE, szWindowClass, MAX_LOADSTRING);

		MyRegisterClass(hAppInstance); // Enregistre la classe de fenêtre
		hMainWnd = CreateWindow(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, NULL, NULL, hAppInstance, NULL); // Crée la fenêtre principale

		if (!hMainWnd)
		{
			return false;
		}

		hAccelTable = LoadAccelerators(hAppInstance, MAKEINTRESOURCE(IDC_ROCKETRACE)); // Charge les raccourcis clavier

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
		wcex.lpszMenuName = 0;      //MAKEINTRESOURCE(IDC_ROCKETRACE);    CREER DES PROBLEMES EN FULLSCREEN AVEC IMGUI
		wcex.lpszClassName = szWindowClass;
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
		while (bLoop)
		{
			UpdateFrame();
		}
	}

	void WindowsEngine::UpdateFrame(bool earlyPresent) {
		ProcessMessages(); // Conditions d'arrêt, interface, messages Windows

		if (bLoop) {
			Animation(earlyPresent);
		}
	}

	void WindowsEngine::Animation(bool earlyPresent) {
		const int64_t CurrentCounterTime = m_Clock.GetTimeCount();	// Méthode pour lire l’heure et calculer le temps écoulé
		const float ElapsedTime = m_Clock.GetTimeBetweenCounts(PreviousCounterTime, CurrentCounterTime);

		if (ElapsedTime > FRAME_INTERVAL || !earlyPresent) {
			PROFILE_BEGIN("1 FRAME");
			if (earlyPresent)
				pDevice->Present();

			ApplyPendingResize();

			UpdateScene(ElapsedTime);	// On met à jour la scène
			RenderScene();				// On rend l’image sur la surface de travail (tampon d’arrière plan) 

			if (!earlyPresent)
				pDevice->Present(); // Utile pendant les resize de fenêtre

			PreviousCounterTime = CurrentCounterTime; // Calcul du temps du prochain affichage
			PROFILE_END("1 FRAME");
		}
	}

	void WindowsEngine::UpdateScene(float ElapsedTime) {
		PROFILE("UPDATE");

		BonusMalusManager::GetInstance().Update();			// On met à jour les bonus/malus

		UpdateInputs();

		VehicleManager::GetInstance().HandleInput();
		UIManager::GetInstance().HandleInputs();

		if (gameState == GAME || gameState == COUNTDOWN) {
			CameraManager::GetInstance().HandleCameras(ElapsedTime);
			LightManager::GetInstance().Update();				// On met à jour les lumières
		}

		if (gameState == GAME) {
			PhysXManager::GetInstance().StepPhysics();		// On simule la physique
			SpaceManager::GetInstance().Update();				// On met à jour la scène
			ParticleManager::GetInstance().Update();			// On met à jour les particules
		}

		AudioManager::GetInstance().Update();
		UIManager::GetInstance().UpdateUI();
	}

	void WindowsEngine::RenderScene() {
		PROFILE("RENDER");
		if (gameState == LOADING) {
			LoadingScreen::GetInstance().Draw();
			return;
		}

		if (gameState == GAME || gameState == PAUSE || gameState == COUNTDOWN) {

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

		if (gameState == GAME || gameState == PAUSE || gameState == COUNTDOWN) {
			SpaceManager::GetInstance().Draw(); // On dessine la scène

			BeginRenderTransparent();
			SpaceManager::GetInstance().DrawTransparent();
			ParticleManager::GetInstance().Render(); // On dessine les particules
			EndRenderTransparent();

			PostFXManager::GetInstance().Apply(); // On applique les effets post rendu
		}

		PostFXManager::GetInstance().EndRenderPostFX();

		if (gameState == GAME || gameState == PAUSE || gameState == COUNTDOWN) {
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
		if (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			// Est-ce un message de fermeture ?
			if (msg.message == WM_QUIT)
			{
				bLoop = false;
			}

			// distribuer le message
			if (!::TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
			{
				::TranslateMessage(&msg);
				::DispatchMessage(&msg);
			}
		}
		return bLoop;
	}

	//  WM_COMMAND	- traite le menu de l'application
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
			WindowsEngine* const pEngine = instance;	// nullptr si le moteur est déjà détruit (ex. MessageBox d'erreur de WinMain)
			if (pEngine && !pEngine->HasFocus()) {
				InputManager::GetInstance().Acquire();
				pEngine->SetFocus(true);
			}

			return DefWindowProc(hWnd, message, wParam, lParam);
		}
		case WM_KILLFOCUS:
		{
			WindowsEngine* const pEngine = instance;
			if (pEngine && pEngine->HasFocus()) {
				pEngine->SetFocus(false);
			}
			break;
		}
		case WM_ACTIVATEAPP:
		{
			// Ca fix le alt-tab pendant le chargement
			WindowsEngine* const pEngine = instance;
			if (pEngine && pEngine->GetDevice()) 
			{
				pEngine->GetDevice()->GetSwapChain()->GetFullscreenState(nullptr, nullptr);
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
			WindowsEngine* pEngine = instance;
			if (wParam == TIMER && pEngine)
			{
				pEngine->UpdateFrame(false);
			}
			break;
		}
		case WM_SIZE:
		{
			WindowsEngine* pEngine = instance;
			if (pEngine && wParam != SIZE_MINIMIZED) {
				pEngine->pendingWidth = LOWORD(lParam);
				pEngine->pendingHeight = HIWORD(lParam);
			}
			return 0;
		}
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
		}
		return 0;
	}

	void WindowsEngine::BeginRenderMiniMap() {
		pDevice->SetViewPort(static_cast<int>(pDevice->GetHeight()/2.75f), static_cast<int>(pDevice->GetHeight()/ 2.75f));
	}
	void WindowsEngine::EndRenderMiniMap() {
		pDevice->SetViewPort(pDevice->GetWidth(), pDevice->GetHeight());
	}

	void WindowsEngine::BeginRenderTransparent() {
		pDevice->EnableAlphaBlend();
		pDevice->DisableDepthBuffer();
	}

	void WindowsEngine::EndRenderTransparent() {
		pDevice->DisableAlphaBlend();
		pDevice->EnableDepthBuffer();
	}

	void WindowsEngine::BeginRenderShadowMaps() {
		pDevice->SetViewPort(2048, 2048);
		pDevice->DisableClipping();
	}

	void WindowsEngine::MidRenderShadowMaps(LightId lightId) {

		ID3D11DeviceContext* pImmediateContext = pDevice->GetImmediateContext();
		ID3D11DepthStencilView* pShadowMapDSV = pDevice->GetShadowMapDSV(lightId);

		pImmediateContext->ClearDepthStencilView(pShadowMapDSV, D3D11_CLEAR_DEPTH, 1.0f, 0);
		pImmediateContext->OMSetRenderTargets(0, nullptr, pShadowMapDSV);
	}

	void WindowsEngine::EndRenderShadowMaps() {
		pDevice->SetViewPort(pDevice->GetWidth(), pDevice->GetHeight());
		pDevice->EnableClipping();
	}

	// ==================================================================================================================================================== //
	// ======================================================================= AUTRES ===================================================================== //
	// ==================================================================================================================================================== //

	void WindowsEngine::SaveScore(float score) {
		if (score > bestScore) {
			std::ofstream fs(UserDataDir() / L"save.bin", std::ios::out | std::ios::binary | std::ios::trunc);
			fs.write(reinterpret_cast<const char*>(&score), sizeof score);
			fs.close();
			bestScore = score;
		}
	}

	void WindowsEngine::ReadScore() {
		std::ifstream inFile(UserDataDir() / L"save.bin", std::ios::binary);
		if (!inFile) {
			bestScore = 0;
			return ;  // Binary file doesn't exist
		}

		// Deserialize positions
		inFile.read(reinterpret_cast<char*>(&bestScore), sizeof(bestScore));
	}

	void WindowsEngine::RandomResize() {
		// Dimensions de la fenêtre
		const int width = disWidth(gen);
		const int height = disHeight(gen);

		// Position de la fenêtre
		const int maxPosX = pDevice->GetScreenWidth() - width;
		const int maxPosY = pDevice->GetScreenHeight() - height;

		disPosX = std::uniform_int_distribution<>(0, maxPosX);
		disPosY = std::uniform_int_distribution<>(0, maxPosY);

		const int posX = disPosX(gen);
		const int posY = disPosY(gen);

		SetResize(posX, posY, width, height);
	}

	void WindowsEngine::SetResize(int posX, int posY, int width, int height) noexcept {
		MoveWindow(hMainWnd, posX, posY, width, height, TRUE);
		//SendMessage(hMainWnd, WM_TIMER, TIMER, 0);
	}

	void WindowsEngine::ApplyPendingResize()
	{
		if (pendingWidth == 0 || pendingHeight == 0) return;

		if (pendingWidth == pDevice->GetWidth() && pendingHeight == pDevice->GetHeight()) return;

		pDevice->UpdateSize(pendingWidth, pendingHeight);
		PostFXManager::GetInstance().UpdateSize(pendingWidth, pendingHeight);
		CameraManager::GetInstance().UpdateSize(pendingWidth, pendingHeight);
		UIManager::GetInstance().UpdateSize(pendingWidth, pendingHeight);
	}

	void WindowsEngine::InitRandom() {
		gen = std::mt19937(rd());

		const int minWidth = static_cast<int>(MIN_WIDTH * pDevice->GetScreenWidth());
		const int minHeight = static_cast<int>(MIN_HEIGHT * pDevice->GetScreenHeight());

		const int maxWidth = static_cast<int>(MAX_WIDTH * pDevice->GetScreenWidth());
		const int maxHeight = static_cast<int>(MAX_HEIGHT * pDevice->GetScreenHeight());

		disWidth = std::uniform_int_distribution<>(minWidth, maxWidth);
		disHeight = std::uniform_int_distribution<>(minHeight, maxHeight);
	}

	WindowsEngine::~WindowsEngine()
	{
		// Un swap chain relâché en plein écran n'est jamais détruit et garde le device en vie (doc DXGI).
		// À faire ici, avant la destruction des managers
		if (pDevice) {
			pDevice->GetSwapChain()->SetFullscreenState(FALSE, nullptr);
		}
	}
} // namespace RocketRace

