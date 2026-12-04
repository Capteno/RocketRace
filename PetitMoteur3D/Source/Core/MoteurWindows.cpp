#include "stdafx.h"
#include "Core/MoteurWindows.h"

#include "Camera/CameraManager.h"
#include "Dispositif/Dispositif.h"
#include "Dispositif/DispositifD3D11.h"
#include "Light/TypeLight.h"
#include "Ressource/resource.h"
#include "Utils/Constantes.h"

#include <memory>
#include <random>

#define TIMER 1
#define TIMERSYS 2

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);                // Use ImGui::GetCurrentContext()
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandlerEx(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, ImGuiIO& io); // Doesn't use ImGui::GetCurrentContext()

namespace PM3D
{
	// ==================================================================================================================================================== //
	// ================================================================== INITIALISATION ================================================================== //
	// ==================================================================================================================================================== //

	HINSTANCE MoteurWindows::hAppInstance;	// handle Windows de l'instance actuelle de l'application

	void MoteurWindows::SetWindowsAppInstance(HINSTANCE hInstance) noexcept
	{
		hAppInstance = hInstance; // Stocke le handle d'instance de l'application, plusieurs fonctions spécifiques en auront besoin
	}

	int MoteurWindows::InitialisationsSpecific()
	{
		// Initialisations de l'application;
		InitAppInstance();
		Show();

		// Initialisation de DirectInput 
		InputManager::GetInstance().Init(hAppInstance, hMainWnd);

		return 0;
	}

	bool MoteurWindows::InitAppInstance() noexcept
	{
		TCHAR szTitle[MAX_LOADSTRING];					// Le texte de la barre de titre

		// Initialise les chaînes globales
		LoadString(hAppInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
		LoadString(hAppInstance, IDC_PETITMOTEUR3D, szWindowClass, MAX_LOADSTRING);

		MyRegisterClass(hAppInstance); // Enregistre la classe de fenêtre
		hMainWnd = CreateWindow(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, NULL, NULL, hAppInstance, NULL); // Crée la fenêtre principale

		if (!hMainWnd)
		{
			return false;
		}

		hAccelTable = LoadAccelerators(hAppInstance, MAKEINTRESOURCE(IDC_PETITMOTEUR3D)); // Charge les raccourcis clavier

		return true;
	}

	ATOM MoteurWindows::MyRegisterClass(HINSTANCE hInstance) noexcept
	{
		WNDCLASSEX wcex;

		wcex.cbSize = sizeof(WNDCLASSEX);

		wcex.style = CS_HREDRAW | CS_VREDRAW;
		wcex.lpfnWndProc = &WndProc;
		wcex.cbClsExtra = 0;
		wcex.cbWndExtra = 0;
		wcex.hInstance = hInstance;
		wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_PETITMOTEUR3D));
		wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
		wcex.hbrBackground = 0;
		wcex.lpszMenuName = 0;      //MAKEINTRESOURCE(IDC_PETITMOTEUR3D);    CREER DES PROBLEMES EN FULLSCREEN AVEC IMGUI
		wcex.lpszClassName = szWindowClass;
		wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
		return RegisterClassEx(&wcex);
	}

	int MoteurWindows::Show() noexcept
	{
		ShowWindow(hMainWnd, SW_SHOWNORMAL);
		UpdateWindow(hMainWnd);

		return 0;
	}

	std::unique_ptr<DispositifD3D11> MoteurWindows::CreationDispositifSpecific(const CDS_MODE
		cdsMode)
	{
		return std::make_unique<DispositifD3D11>(cdsMode, hMainWnd);
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RUNNING ===================================================================== //
	// ==================================================================================================================================================== //

	bool MoteurWindows::RunSpecific() noexcept
	{
		MSG msg;

		// Y-a-t'il un message Windows à traiter?
		if (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			// Est-ce un message de fermeture ?
			if (msg.message == WM_QUIT)
			{
				bBoucle = false;
			}

			// distribuer le message
			if (!::TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
			{
				::TranslateMessage(&msg);
				::DispatchMessage(&msg);
			}
		}
		return bBoucle;
	}

	//  WM_COMMAND	- traite le menu de l'application
	//  WM_PAINT	- dessine la fenêtre principale
	//  WM_DESTROY	- génère un message d'arrêt et retourne
	LRESULT CALLBACK MoteurWindows::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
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
			MoteurWindows* pMonMoteur = &MoteurWindows::GetInstance();
			if (pMonMoteur && !pMonMoteur->HasFocus()) {
				InputManager::GetInstance().Acquire();
				pMonMoteur->SetFocus(true);
			}

			return DefWindowProc(hWnd, message, wParam, lParam);
		}
		case WM_KILLFOCUS:
		{
			MoteurWindows* pMonMoteur = &MoteurWindows::GetInstance();
			if (pMonMoteur && pMonMoteur->HasFocus()) {
				pMonMoteur->SetFocus(false);
			}
			break;
		}
		case WM_ENTERSIZEMOVE:
		{
			SetTimer(hWnd, TIMER, static_cast<UINT>(ECART_TEMPS * 1000), NULL);
			break;
		}
		case WM_EXITSIZEMOVE:
		{
			KillTimer(hWnd, TIMER);
			break;
		}
		case WM_TIMER:
		{
			MoteurWindows* pMonMoteur = &MoteurWindows::GetInstance();
			if (pMonMoteur && pMonMoteur->GetDispositif()) {
				if (wParam == TIMER || wParam == TIMERSYS) {
					ImGuiManager::GetInstance().nTimer++ ;
					RECT rc;
					GetClientRect(hWnd, &rc);
					int width = rc.right - rc.left;
					int height = rc.bottom - rc.top;

					if (width == 0) width = 1;
					if (height == 0) height = 1;

					pMonMoteur->GetDispositif()->UpdateSize(width, height);

					CameraManager::GetInstance().UpdateSize(width, height);
					UIManager::GetInstance().UpdateSize(width, height);

					pMonMoteur->UpdateFrame(false);

					if (wParam == TIMERSYS) {
						KillTimer(hWnd, TIMERSYS);
					}	
				}
			}
			break;
		}
		case WM_SIZE:
		{
			MoteurWindows* pMonMoteur = &MoteurWindows::GetInstance();
			if (pMonMoteur && wParam != SIZE_MINIMIZED) {
				//if (pMonMoteur && pMonMoteur->GetDispositif() && wParam == SIZE_MAXIMIZED) {
				SendMessage(hWnd, WM_TIMER, TIMER, 0);
			}
			return 0;
		}
		case WM_SYSCOMMAND:
		{
			if (wParam == SC_RESTORE) {
				SetTimer(hWnd, TIMERSYS, 1, NULL); // 1ms pour éviter les problèmes de delay
			}
			return DefWindowProc(hWnd, message, wParam, lParam);
		}
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
		}
		return 0;
	}

	// Gestionnaire de messages pour la boîte de dialogue À propos de.
	INT_PTR CALLBACK MoteurWindows::About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) noexcept
	{
		UNREFERENCED_PARAMETER(lParam);
		switch (message)
		{
		case WM_INITDIALOG:
			return TRUE;

		case WM_COMMAND:
			if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
			{
				EndDialog(hDlg, LOWORD(wParam));
				return TRUE;
			}
			break;
		}
		return FALSE;
	}

	void MoteurWindows::BeginRenderSceneSpecific()
	{
		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		ID3D11RenderTargetView* pRenderTargetView = pDispositif->GetRenderTargetView();

		// On efface la surface de rendu 
		pImmediateContext->ClearRenderTargetView(pRenderTargetView, COULEUR);

		// On réinitialise le tampon de profondeur
		ID3D11DepthStencilView* pDepthStencilView = pDispositif -> GetDepthStencilView();
		pImmediateContext->ClearDepthStencilView(pDepthStencilView, D3D11_CLEAR_DEPTH, 1.0f, 0);

		pImmediateContext->OMSetRenderTargets(1, &pRenderTargetView, pDepthStencilView);
	}

	void MoteurWindows::EndRenderSceneSpecific() noexcept
	{

	}

	void MoteurWindows::BeginRenderMiniMap() {
		pDispositif->SetViewPort(static_cast<int>(pDispositif->GetHauteur()/2.75f), static_cast<int>(pDispositif->GetHauteur()/ 2.75f));
	}
	void MoteurWindows::EndRenderMiniMap() {
		pDispositif->SetViewPort(pDispositif->GetLargeur(), pDispositif->GetHauteur());
	}

	void MoteurWindows::BeginRenderTransparent() {
		pDispositif->ActiverMelangeAlpha();
		pDispositif->DesactiverDepthBuffer();
	}

	void MoteurWindows::EndRenderTransparent() {
		pDispositif->DesactiverMelangeAlpha();
		pDispositif->ActiverDepthBuffer();
	}

	void MoteurWindows::BeginRenderShadowMaps() {
		pDispositif->SetViewPort(2048, 2048);
		pDispositif->DesactiverClipping();
	}

	void MoteurWindows::MidRenderShadowMaps(STypeLight::Enum typeLight) {

		ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
		ID3D11DepthStencilView* pShadowMapDSV = pDispositif->GetShadowMapDSV(typeLight);

		pImmediateContext->ClearDepthStencilView(pShadowMapDSV, D3D11_CLEAR_DEPTH, 1.0f, 0);
		pImmediateContext->OMSetRenderTargets(0, nullptr, pShadowMapDSV);
	}

	void MoteurWindows::EndRenderShadowMaps() {
		pDispositif->SetViewPort(pDispositif->GetLargeur(), pDispositif->GetHauteur());
		pDispositif->ActiverClipping();
	}

	// ==================================================================================================================================================== //
	// ======================================================================= AUTRES ===================================================================== //
	// ==================================================================================================================================================== //

	int64_t MoteurWindows::GetTimeSpecific() const noexcept
	{
		return m_Horloge.GetTimeCount();
	}

	float MoteurWindows::GetTimeIntervalsInSec(int64_t start,
		int64_t stop) const noexcept
	{
		return m_Horloge.GetTimeBetweenCounts(start, stop);
	}

	void MoteurWindows::RandomResize() {
		// Dimensions de la fenêtre
		const int width = disWidth(gen);
		const int height = disHeight(gen);

		// Position de la fenêtre
		const int maxPosX = pDispositif->GetLargeurEcran() - width;
		const int maxPosY = pDispositif->GetHauteurEcran() - height;

		disPosX = std::uniform_int_distribution<>(0, maxPosX);
		disPosY = std::uniform_int_distribution<>(0, maxPosY);

		const int posX = disPosX(gen);
		const int posY = disPosY(gen);

		SetResize(posX, posY, width, height);
	}

	void MoteurWindows::SetResize(int posX, int posY, int width, int height) noexcept {
		MoveWindow(hMainWnd, posX, posY, width, height, TRUE);
		SendMessage(hMainWnd, WM_TIMER, TIMER, 0);
	}

	void MoteurWindows::InitRandom() {
		gen = std::mt19937(rd());

		const int minWidth = static_cast<int>(MIN_WIDTH * pDispositif->GetLargeurEcran());
		const int minHeight = static_cast<int>(MIN_HEIGHT * pDispositif->GetHauteurEcran());

		const int maxWidth = static_cast<int>(MAX_WIDTH * pDispositif->GetLargeurEcran());
		const int maxHeight = static_cast<int>(MAX_HEIGHT * pDispositif->GetHauteurEcran());

		disWidth = std::uniform_int_distribution<>(minWidth, maxWidth);
		disHeight = std::uniform_int_distribution<>(minHeight, maxHeight);
	}
} // namespace PM3D

