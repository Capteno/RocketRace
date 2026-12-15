#include "stdafx.h"
#include "Gameplay/ScoreManager.h"

#include "Utils/Paths.h"


#include <fstream>

namespace RocketRace
{
	void ScoreManager::Load()
	{
		std::ifstream file(UserDataDir() / L"save.bin", std::ios::binary);
		if (!file) {
			bestScore = 0.0f;	// première partie : pas encore de fichier
			return;
		}
		file.read(reinterpret_cast<char*>(&bestScore), sizeof(bestScore));
	}

	void ScoreManager::Save(float score)
	{
		if (score > bestScore) {
			std::ofstream file(UserDataDir() / L"save.bin", std::ios::binary | std::ios::trunc);
			file.write(reinterpret_cast<const char*>(&score), sizeof(score));
			bestScore = score;
		}
	}
} // namespace RocketRace
