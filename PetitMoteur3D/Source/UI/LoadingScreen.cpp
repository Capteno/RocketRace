#include "stdafx.h"
#include "UI/LoadingScreen.h"
#include "Core/MoteurWindows.h"

void LoadingScreen::Init() {
	width = MoteurWindows::GetInstance().GetDispositif()->GetLargeur();
	height = MoteurWindows::GetInstance().GetDispositif()->GetHauteur();
	std::unique_ptr<AfficheurSprite> pAfficheurSprite = std::make_unique<AfficheurSprite>();
	SetMesh(std::move(pAfficheurSprite));
	mesh->AjouterSprite("Textures/NewLoadingScreen.dds", 0, height, width, height);
	Draw();
}
void LoadingScreen::Quit() noexcept {
}
void LoadingScreen::Draw() {
	mesh->Draw();
}