// Main.cpp : point d'entrée de l'application.
//

#include "stdafx.h"

#include "Core/WindowsEngine.h"
#include "Utils/DXError.h"
#include "Utils/util.h"

#include <cstdio>
#include <filesystem>
#include <format>
#include <string>

using namespace RocketRace;

int APIENTRY _tWinMain(
	_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPTSTR    lpCmdLine,
	_In_ int       cmdShow)
{
	// Pour ne pas avoir d'avertissement
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(cmdShow);

#ifdef _DEBUG
	AllocConsole();                                   // ouvre une fenêtre console à côté du jeu
	FILE* f = nullptr;
	freopen_s(&f, "CONOUT$", "w", stdout);            // printf, std::cout, PhysX
	freopen_s(&f, "CONOUT$", "w", stderr);            // std::cerr
#endif

	// Version distribuée (Tools/Package.ps1) : Data/ est à côté de l'exe, on s'y place pour que les chemins
	// relatifs marchent même lancé depuis un raccourci ou une console. En dev, le dossier de travail reste Game/.
	std::error_code ec;
	if (std::filesystem::exists(ExeDir() / L"Data", ec)) {
		std::filesystem::current_path(ExeDir(), ec);
	}

	try
	{
		// Le moteur possède tous les managers : ils sont construits ici et détruits à la sortie de ce bloc
		WindowsEngine engine;

		// Spécifiques à une application Windows
		engine.SetWindowsAppInstance(hInstance);

		// Initialisation du moteur
		engine.Initialize();

		// Boucle d'application
		engine.Run();

		printf("RocketRace done.\n");

		return 1;
	}
	catch (const DXError& error)	// Échec d'un appel DirectX / COM (ThrowIfFailed, DXCreate)
	{
		wchar_t errorMessage[MAX_LOADSTRING] = L"Erreur DirectX";
		if (error.code != 0) { ::LoadString(hInstance, error.code, errorMessage, MAX_LOADSTRING); }

		const std::wstring message = std::format(L"{}\n\nHRESULT : 0x{:08X}\n{} (ligne {})",
			errorMessage,
			static_cast<unsigned long>(error.hr),
			std::filesystem::path(error.location.file_name()).filename().wstring(),
			error.location.line());
		::MessageBox(nullptr, message.c_str(), L"Erreur", MB_ICONWARNING);
		return 99;
	}
	catch (int errorCode)	// Autres erreurs du moteur (ex. OBJLoader)
	{
		wchar_t errorMessage[MAX_LOADSTRING]; // Un message d'erreur selon le code 
		::LoadString(hInstance, errorCode, errorMessage, MAX_LOADSTRING);
		::MessageBox(nullptr, errorMessage, L"Erreur", MB_ICONWARNING);
		return 99;
	}
	catch (const std::exception& error)   // Autres erreurs (ex. OBJLoader)
	{
		::MessageBoxA(nullptr, error.what(), "Erreur", MB_ICONWARNING);
		return 99;
	}
}
