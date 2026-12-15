#pragma once

namespace RocketRace
{
	// Écran ou phase en cours ; l'état courant est porté par WindowsEngine (GetGameState / SetGameState)
	enum class GameState { TitleScreen, Countdown, Game, Pause, EndScreen, Loading };
} // namespace RocketRace
