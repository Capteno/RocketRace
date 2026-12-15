#pragma once

#include "Utils/Singleton.h"

namespace RocketRace
{
	// Meilleur score : le plus long temps de survie, en secondes, conservé dans UserDataDir()/save.bin
	class ScoreManager : public Singleton<ScoreManager>
	{
	public:
		void Load();
		void Save(float score);	// n'écrit que si score bat le record
		float GetBest() const noexcept { return bestScore; }

	private:
		float bestScore = 0.0f;
	};
} // namespace RocketRace
