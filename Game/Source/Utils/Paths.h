#pragma once

#include <filesystem>
#include <string>
#include <string_view>

namespace RocketRace
{
	const std::filesystem::path& ExeDir();

	// Fichier du jeu sous Data/ : chemin relatif au dossier de travail (Game/ en dev, dossier de l'exe une fois packagé)
	std::string DataPath(std::string_view relativePath);
	std::wstring DataPath(std::wstring_view relativePath);

	// Dossier des fichiers écrits par le jeu (save, imgui.ini, caches) : UserData\ à côté de l'exe, créé au besoin.
	// Le jeu doit donc être dans un dossier modifiable : sinon, ni score ni cache ne sont enregistrés.
	const std::filesystem::path& UserDataDir();

	// Cache dérivé d'un fichier de Data/ : UserDataDir()/Cache/<chemin du fichier>.<date-taille de la source><suffix>.
	// La date et la taille dans le nom invalident le cache dès que la source change.
	std::filesystem::path CachePath(const std::string& dataFile, std::string_view suffix);
} // namespace RocketRace
