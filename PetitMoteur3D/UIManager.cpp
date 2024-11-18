#include "stdafx.h"
#include "UIManager.h"
#include "MoteurWindows.h"


std::function<void()> f_void = []() {};
std::function<void()> f_pause = [&]() {
	MoteurWindows::GetInstance().SetGameState(!MoteurWindows::GetInstance().IsGamePaused());
	if (MoteurWindows::GetInstance().IsGamePaused()) Chronometer::GetInstance().Pause();
	else Chronometer::GetInstance().Resume();	};
std::function<void()> f_restart = [&]() {
	CameraManager::GetInstance().ResetToThirdPersonCamera();
	PhysXManager::GetInstance().RespawnVehicle();
	MoteurWindows::GetInstance().SetGameState(false); };

void UIManager::AddUIObject(std::string id, XMINT2 position, XMINT2 size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::string fontId, AlignmentLine alignmentLine, AlignmentCol alignmentCol, std::function<void()>& _f) {

    auto pTexte = std::make_unique<AfficheurTexte>(MoteurWindows::GetInstance().GetDispositif(), size.x, size.y,
        fonts[fontId].get(), _brushColor, _backgroundColor); 
	switch (alignmentLine)
	{
		case TOP:
			pTexte->AlignTop();
			break;
		case BOT:
			pTexte->AlignBot();
			break;
		case CENTERLINE:
			pTexte->AlignCenterLine();
			break;
		default:
			break;
	}
	switch (alignmentCol)
	{
	case LEFT:
		pTexte->AlignLeft();
		break;
	case RIGHT:
		pTexte->AlignRight();
		break;
	case CENTERCOL:
		pTexte->AlignCenterCol();
		break;
	default:
		break;
	}
    mesh->AjouterSpriteTexte(pTexte->GetTextureView(), position.x, position.y);
	
    uiObjects.insert(std::pair{ id, new UIElement(std::move(pTexte), 
        XMFLOAT2(static_cast<float>(position.x)/width, static_cast<float>(position.y)/height), 
        XMFLOAT2(static_cast<float>(size.x) / width, static_cast<float>(size.y) / height), _brushColor, _backgroundColor, _f) });
}

void UIManager::Init() {

	//======================================================================= UI ==========================================================================
	// Création d’un objet sprite
	// Création de l’afficheur de sprites et ajout des sprites
	std::unique_ptr<AfficheurSprite> pAfficheurSprite =
		std::make_unique<AfficheurSprite>(MoteurWindows::GetInstance().GetDispositif());
	/*pAfficheurSprite->AjouterSprite("Textures/Transparent.dds", 200, 400);
	pAfficheurSprite->AjouterSprite("Textures/uneTexture.dds", 500, 500, 100, 100);
	pAfficheurSprite->AjouterSprite("Textures/uneTexture.dds", 800, 200, 100, 100);*/
	AfficheurTexte::Init();
	SetMesh(std::move(pAfficheurSprite));
	const Gdiplus::FontFamily oFamily(L"Bauhaus 93", nullptr);
	const Gdiplus::FontFamily oFamily2(L"Arial", nullptr);
	auto pPolice1 = std::make_unique<Gdiplus::Font>(&oFamily, 26.0f,
		Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
	AddFont("regular", std::move(pPolice1));
	auto pPolice2 = std::make_unique<Gdiplus::Font>(&oFamily2, 40.0f,
		Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
	AddFont("big", std::move(pPolice2));
	
	const float width = static_cast<float>(MoteurWindows::GetInstance().GetDispositif()->GetLargeur());
	const float height = static_cast<float>(MoteurWindows::GetInstance().GetDispositif()->GetHauteur());
	UpdateSize(width, height);
	AddUIObject("chrono", XMINT2(0, 100), XMINT2(300, 50),
		XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::TOP, AlignmentCol::LEFT, f_void);
	AddUIObject("speed", XMINT2(0, 50), XMINT2(300, 50),
		XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::TOP, AlignmentCol::LEFT, f_void);
	AddUIObject("pauseButton", XMINT2(width - 50, 50), XMINT2(50, 50),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_pause);
	UpdateUIObject("pauseButton", std::wstring(L"||"));
	AddUIObject("pauseMenu", XMINT2(width / 2 - 75, height / 2-25), XMINT2(150, 50),
		XMINT4(255, 0, 0, 0), XMINT4(80, 255, 255, 255), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_void);
	UpdateUIObject("pauseMenu", std::wstring(L"Pause"));
	HideUIObject("pauseMenu");
	AddUIObject("resumeButton", XMINT2(width / 2 - 150, height / 2 + 50), XMINT2(100, 30),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_pause);
	UpdateUIObject("resumeButton", std::wstring(L"Resume"));
	HideUIObject("resumeButton");
	AddUIObject("restartButton", XMINT2(width / 2 + 50, height / 2 + 50), XMINT2(100, 30),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_restart);
	UpdateUIObject("restartButton", std::wstring(L"Restart"));
	HideUIObject("restartButton");

}

void UIManager::HandleInputs() {

	if (InputManager::GetInstance()->ToucheRelachee(DIK_ESCAPE)) {
		f_pause();
	}
	if (InputManager::GetInstance()->ToucheRelachee(DIK_BACK) && MoteurWindows::GetInstance().IsGamePaused()) {
		f_restart();
	}
	if (InputManager::GetInstance()->is_leftbutton_released()) {
		auto& etatSouris = InputManager::GetInstance()->AncienEtatSouris();
		UIManager::GetInstance().DetectClickOnButton(InputManager::GetInstance()->mouseX, InputManager::GetInstance()->mouseY, 0);
	}	// Est-il temps de rendre l’image ?
}

void UIManager::UpdateUI() {
	if (!MoteurWindows::GetInstance().IsGamePaused()) {
		HideUIObject("pauseMenu");
		HideUIObject("resumeButton");
		HideUIObject("restartButton");
	}
	else {
		ShowUIObject("pauseMenu");
		ShowUIObject("resumeButton");
		ShowUIObject("restartButton");
	}
	UpdateUIObject("speed",std::to_wstring((int)abs(PhysXManager::GetInstance().GetVehicle()->GetCurrentSpeed())) + L" km/h");
	UpdateUIObject("chrono", L"Elapsed Time : " + std::to_wstring((int)Chronometer::GetInstance().Elapsed()) + L" sec");

}

void UIManager::DetectClickOnButton(long x, long y, long z) {
	for (auto& pair : uiObjects) {
		if (pair.second->IsPressed(static_cast<float>(x) / width, static_cast<float>(y) / height))
			pair.second->f();
	}
}