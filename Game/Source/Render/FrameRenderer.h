#pragma once

#include "Gameplay/GameState.h"

namespace RocketRace
{
	// Ordre de rendu d'une image : ombres, scène, transparents, post-traitements, minimap, UI
	namespace FrameRenderer
	{
		void Render(GameState gameState);
	}
} // namespace RocketRace
