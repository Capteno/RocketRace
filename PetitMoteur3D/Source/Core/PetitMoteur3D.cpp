// PetitMoteur3D.cpp : définit le point d'entrée pour l'application.
//

#include "stdafx.h"
#include "Core/PetitMoteur3D.h"

#include "Core/MoteurWindows.h"
#include "Utils/DXError.h"

#include <cstdio>
#include <filesystem>
#include <format>
#include <string>

using namespace PM3D;

int APIENTRY _tWinMain(
	_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPTSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	// Pour ne pas avoir d'avertissement
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);

#ifdef _DEBUG
	AllocConsole();                                   // ouvre une fenêtre console à côté du jeu
	FILE* f = nullptr;
	freopen_s(&f, "CONOUT$", "w", stdout);            // printf, std::cout, PhysX
	freopen_s(&f, "CONOUT$", "w", stderr);            // std::cerr
#endif

	try
	{
		// Création de l'objet Moteur
		MoteurWindows& rMoteur = MoteurWindows::GetInstance();

		// Spécifiques à une application Windows
		rMoteur.SetWindowsAppInstance(hInstance);

		// Initialisation du moteur
		rMoteur.Initialisations();

		// Boucle d'application
		rMoteur.Run();

		return 1;
	}
	catch (const DXError& error)	// Échec d'un appel DirectX / COM (ThrowIfFailed, DXCreate)
	{
		wchar_t szErrMsg[MAX_LOADSTRING] = L"Erreur DirectX";
		if (error.code != 0) { ::LoadString(hInstance, error.code, szErrMsg, MAX_LOADSTRING); }

		const std::wstring message = std::format(L"{}\n\nHRESULT : 0x{:08X}\n{} (ligne {})",
			szErrMsg,
			static_cast<unsigned long>(error.hr),
			std::filesystem::path(error.location.file_name()).filename().wstring(),
			error.location.line());
		::MessageBox(nullptr, message.c_str(), L"Erreur", MB_ICONWARNING);
		return 99;
	}
	catch (int codeErreur)	// Autres erreurs du moteur (ex. ChargeurOBJ)
	{
		wchar_t szErrMsg[MAX_LOADSTRING]; // Un message d'erreur selon le code 
		::LoadString(hInstance, codeErreur, szErrMsg, MAX_LOADSTRING);
		::MessageBox(nullptr, szErrMsg, L"Erreur", MB_ICONWARNING);
		return 99;
	}

}
