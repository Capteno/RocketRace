#include "stdafx.h"
#include "UI/LoadingScreen.h"

#include "Core/WindowsEngine.h"
#include "UI/SpriteRenderer.h"
#include "Utils/Paths.h"

#include <memory>

namespace RocketRace
{
	void LoadingScreen::Init() {
		width = WindowsEngine::GetInstance().GetDevice()->GetWidth();
		height = WindowsEngine::GetInstance().GetDevice()->GetHeight();
		spriteRenderer = std::make_unique<SpriteRenderer>();
		spriteRenderer->AddSprite(DataPath("Textures/NewLoadingScreen.dds"), 0, height, width, height);
		Draw();
	}
	void LoadingScreen::Quit() noexcept {
	}
	void LoadingScreen::Draw() {
		spriteRenderer->Draw();
	}
} // namespace RocketRace
