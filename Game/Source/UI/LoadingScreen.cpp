#include "stdafx.h"
#include "UI/LoadingScreen.h"

#include "Core/WindowsEngine.h"
#include "UI/SpriteRenderer.h"
#include "Utils/util.h"

#include <memory>

namespace RocketRace
{
	void LoadingScreen::Init() {
		width = WindowsEngine::GetInstance().GetDevice()->GetWidth();
		height = WindowsEngine::GetInstance().GetDevice()->GetHeight();
		std::unique_ptr<SpriteRenderer> pSpriteRenderer = std::make_unique<SpriteRenderer>();
		SetMesh(std::move(pSpriteRenderer));
		mesh->AddSprite(DataPath("Textures/NewLoadingScreen.dds"), 0, height, width, height);
		Draw();
	}
	void LoadingScreen::Quit() noexcept {
	}
	void LoadingScreen::Draw() {
		mesh->Draw();
	}
} // namespace RocketRace
