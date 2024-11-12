#include "stdafx.h"
#include "resource.h"
#include "MoteurWindows.h"
#include "CameraManager.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);                // Use ImGui::GetCurrentContext()
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandlerEx(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, ImGuiIO& io); // Doesn't use ImGui::GetCurrentContext()

namespace PM3D
{

HINSTANCE MoteurWindows::hAppInstance;	// handle Windows de l'instance actuelle de l'application

//   FONCTION : SetWindowsAppInstance(HANDLE, int)
//
//   BUT : Prend en note le handle de l'instance
//
void MoteurWindows::SetWindowsAppInstance(HINSTANCE hInstance)
{
	hAppInstance = hInstance; // Stocke le handle d'instance de l'application, plusieurs fonctions spécifiques en auront besoin
}

//   FONCTION : InitAppInstance()
//
//   BUT :  Effectue des opérations d'initialisation de l'application
//
//   COMMENTAIRES :
//
//        Dans cette fonction, nous enregistrons le handle de l'instance dans une variable globale, puis
//        créons et affichons la fenêtre principale du programme.
//
bool MoteurWindows::InitAppInstance()
{
	TCHAR szTitle[MAX_LOADSTRING];					// Le texte de la barre de titre

	// Initialise les chaînes globales
	LoadString(hAppInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
	LoadString(hAppInstance, IDC_PETITMOTEUR3D, szWindowClass, MAX_LOADSTRING);
	MyRegisterClass(hAppInstance);

	hMainWnd = CreateWindow(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, NULL, NULL, hAppInstance, NULL);

	if (!hMainWnd)
	{
		return false;
	}

	hAccelTable = LoadAccelerators(hAppInstance, MAKEINTRESOURCE(IDC_PETITMOTEUR3D));

	return true;
}

//
//  FONCTION : MyRegisterClass()
//
//  BUT : inscrit la classe de fenêtre.
//
//  COMMENTAIRES :
//
//    Cette fonction et son utilisation sont nécessaires uniquement si vous souhaitez que ce code
//    soit compatible avec les systèmes Win32 avant la fonction 'RegisterClassEx'
//    qui a été ajoutée à Windows 95. Il est important d'appeler cette fonction
//    afin que l'application dispose des petites icônes correctes qui lui sont
//    associées.
//
//	  FJ:  Copie-coller de la fonction MyRegisterClass générée automatiquement
//

ATOM MoteurWindows::MyRegisterClass(HINSTANCE hInstance)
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
	wcex.lpszMenuName = MAKEINTRESOURCE(IDC_PETITMOTEUR3D);
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

	return RegisterClassEx(&wcex);
}

int MoteurWindows::Show()
{
	ShowWindow(hMainWnd, SW_SHOWNORMAL);
	UpdateWindow(hMainWnd);

	return 0;
}

//
//	FONCTION : RunSpecific
//
//	BUT :	Éléments internes de la boucle de l'application (Boucle message)
//
//	NOTES:
//		Il s'agit d'une version modifiée spécifiquement pour nos besoins des
//		éléments de la boucle message de Windows
//
bool MoteurWindows::RunSpecific()
{
	MSG msg;
	bool bBoucle = true;

	// Y-a-t'il un message Windows à traiter?
	if (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
	{
		if (msg.message == WM_SIZE) {
			ImGui_ImplDX11_InvalidateDeviceObjects();
		}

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

int MoteurWindows::InitialisationsSpecific()
{
	// Initialisations de l'application;
	InitAppInstance();
	Show();

	// Initialisation de DirectInput 
	inputManager.Init(hAppInstance, hMainWnd);
	return 0;
}

//  FONCTION : WndProc(HWND, unsigned, WORD, LONG)
//
//  BUT :  traite les messages pour la fenêtre principale.
//
//  WM_COMMAND	- traite le menu de l'application
//  WM_PAINT	- dessine la fenêtre principale
//  WM_DESTROY	- génère un message d'arrêt et retourne
//
//
LRESULT CALLBACK MoteurWindows::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	int wmId, wmEvent;
	PAINTSTRUCT ps;
	HDC hdc;

	if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam)) {
		return true;
	}

	switch (message)
	{
	case WM_COMMAND:
		wmId = LOWORD(wParam);
		wmEvent = HIWORD(wParam);
		// Analyse les sélections de menu :
		switch (wmId)
		{
		case IDM_ABOUT:
			DialogBox(hAppInstance, (LPCTSTR)IDD_ABOUTBOX, hWnd, (DLGPROC)About);
			break;
		case IDM_EXIT:
			DestroyWindow(hWnd);
			break;
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
		}
		break;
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
			pMonMoteur->inputManager.Acquire();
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
	case WM_SIZE:
	{
		MoteurWindows* pMonMoteur = &MoteurWindows::GetInstance();
		if (pMonMoteur && pMonMoteur->GetDispositif()) {
			
			int width = LOWORD(lParam);
			int height = HIWORD(lParam);

			CameraManager::GetInstance().ChangeSize(width, height);
			


			//DXGI_MODE_DESC* modeDesc = new DXGI_MODE_DESC();
			//modeDesc->Width = width;
			//modeDesc->Height = height;
			//modeDesc->RefreshRate.Numerator = 60;
			//modeDesc->RefreshRate.Denominator = 1;
			//modeDesc->Format = DXGI_FORMAT_R8G8B8A8_UNORM;

			//pMonMoteur->GetDispositif()->Relacher();
			////pMonMoteur->GetDispositif()->GetSwapChain()->ResizeTarget(modeDesc);
			////pMonMoteur->GetDispositif()->GetSwapChain()->ResizeBuffers(2, width, height, DXGI_FORMAT_R8G8B8A8_UNORM, 0);

			///*sd.BufferCount = 1;
			//sd.BufferDesc.Width = largeurEcran;
			//sd.BufferDesc.Height = hauteurEcran;
			//sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			//sd.BufferDesc.RefreshRate.Numerator = 60;
			//sd.BufferDesc.RefreshRate.Denominator = 1;
			//sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
			//sd.OutputWindow = hWnd;
			//sd.SampleDesc.Count = 1;
			//sd.SampleDesc.Quality = 0;*/




			
			
			return 0;
					}
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}
	return 0;
}

// Gestionnaire de messages pour la boîte de dialogue À propos de.
INT_PTR CALLBACK MoteurWindows::About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);
	switch (message)
	{
	case WM_INITDIALOG:
		return (INT_PTR)TRUE;

	case WM_COMMAND:
		if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
		{
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}
		break;
	}
	return (INT_PTR)FALSE;
}
// 
// FONCTION : GetTimeSpecific 
// 
// BUT : Fonction responsable d’obtenir l’heure système en
// millièmes de seconde 
// 
// 
int64_t MoteurWindows::GetTimeSpecific() const
{
	return m_Horloge.GetTimeCount();
}
double MoteurWindows::GetTimeIntervalsInSec(int64_t start,
	int64_t stop) const
{
	return m_Horloge.GetTimeBetweenCounts(start, stop);
}

// FONCTION : CreationDispositifSpecific 
// 
// BUT : Fonction responsable de créer le 
// dispositif selon certains paramètres 
// NOTES: 
// CDS_MODE: CDS_FENETRE application fenêtrée 
// CDS_PLEIN_ECRAN application plein écran 
// 
DispositifD3D11* MoteurWindows::CreationDispositifSpecific(const CDS_MODE
	cdsMode)
{
	return new DispositifD3D11(cdsMode, hMainWnd);
}

void MoteurWindows::BeginRenderSceneSpecific()
{
	ID3D11DeviceContext* pImmediateContext = pDispositif->GetImmediateContext();
	ID3D11RenderTargetView* pRenderTargetView = pDispositif->GetRenderTargetView();
	// On efface la surface de rendu 
	float Couleur[4] = { 0.5f, 0.5f, 0.5f, 0.5f }; // RGBA - Vert pour le moment { 0.0f, 0.5f, 0.0f, 1.0f }
	pImmediateContext->ClearRenderTargetView(pRenderTargetView, Couleur);

	// On réinitialise le tampon de profondeur
	ID3D11DepthStencilView* pDepthStencilView = pDispositif -> GetDepthStencilView();
	pImmediateContext->ClearDepthStencilView(pDepthStencilView,
	D3D11_CLEAR_DEPTH, 1.0f, 0);

}

void MoteurWindows::EndRenderSceneSpecific()
{

}

} // namespace PM3D




