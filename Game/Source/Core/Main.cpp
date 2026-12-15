// Main.cpp : point d'entrée de l'application.
//

#include "stdafx.h"

#include "Core/WindowsEngine.h"
#include "Utils/Paths.h"

#include <cstdio>
#include <filesystem>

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
	catch (const std::exception& error)	// toutes les erreurs du jeu (DXError, OBJLoader) et de la bibliothèque standard ; what() est en ANSI
	{
		::MessageBoxA(nullptr, error.what(), "Erreur", MB_ICONWARNING);
		return 99;
	}
}
