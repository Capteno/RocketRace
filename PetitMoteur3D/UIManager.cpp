#include "stdafx.h"
#include "UIManager.h"
#include "MoteurWindows.h"
#include <iomanip>
#include <sstream>
#include "UITexte.h"
#include "UIImage.h"
#include "AudioManager.h"
#include "MiniMapMesh.h"
#include "functions.h"

void UIManager::AddUIText(std::string id, XMINT2 position, XMINT2 size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::string fontId, AlignmentLine alignmentLine, AlignmentCol alignmentCol, std::function<void()>& _f) {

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
    int key = mesh->AjouterSpriteTexte(pTexte->GetTextureView(), position.x, position.y);
	
    uiObjects.insert(std::pair{ id, new UITexte(std::move(pTexte), 
        XMFLOAT2(static_cast<float>(position.x)/width, static_cast<float>(position.y)/height), 
        XMFLOAT2(static_cast<float>(size.x) / width, static_cast<float>(size.y) / height), _brushColor, _backgroundColor, key, _f) });
}

void UIManager::AddUIText(std::string id, XMINT2 position, XMINT2 size, XMINT4 _brushColor, XMINT4 _backgroundColor, std::string fontId, AlignmentLine alignmentLine, AlignmentCol alignmentCol) {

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
	int key = mesh->AjouterSpriteTexte(pTexte->GetTextureView(), position.x, position.y);

	uiObjects.insert(std::pair{ id, new UITexte(std::move(pTexte),
		XMFLOAT2(static_cast<float>(position.x) / width, static_cast<float>(position.y) / height),
		XMFLOAT2(static_cast<float>(size.x) / width, static_cast<float>(size.y) / height), _brushColor, _backgroundColor, key) });
}

void UIManager::AddUIImage(std::string id, XMINT2 position, XMINT2 size, std::string texture, std::function<void()>& _f) {
	int key = mesh->AjouterSprite(texture, position.x, position.y, size.x, size.y);

	uiObjects.insert(std::pair{ id, new UIImage(
		XMFLOAT2(static_cast<float>(position.x) / width, static_cast<float>(position.y) / height),
		XMFLOAT2(static_cast<float>(size.x) / width, static_cast<float>(size.y) / height), key, _f) });
}
void UIManager::AddUIBar(std::string id, XMINT2 position, XMINT2 size, std::string texture, std::function<void()>& _f) {
	int key = bar->AjouterSprite(texture, position.x, position.y, size.x, size.y);

	uiObjects.insert(std::pair{ id, new UIImage(
		XMFLOAT2(static_cast<float>(position.x) / width, static_cast<float>(position.y) / height),
		XMFLOAT2(static_cast<float>(size.x) / width, static_cast<float>(size.y) / height), key, _f) });
}

void UIManager::Init() {
	//======================================================================= UI ==========================================================================
	// Création d’un objet sprite
	// Création de l’afficheur de sprites et ajout des sprites
	std::unique_ptr<AfficheurSprite> pAfficheurSprite = std::make_unique<AfficheurSprite>();
	// Creation de la barre
	std::unique_ptr<AfficheurSprite> pAfficheurSprite2 = std::make_unique<AfficheurSprite>("Bar");
	bar = std::move(pAfficheurSprite2);
	/*pAfficheurSprite->AjouterSprite("Textures/Transparent.dds", 200, 400);
	pAfficheurSprite->AjouterSprite("Textures/uneTexture.dds", 500, 500, 100, 100);
	pAfficheurSprite->AjouterSprite("Textures/uneTexture.dds", 800, 200, 100, 100);*/
	AfficheurTexte::Init();
	SetMesh(std::move(pAfficheurSprite));
	Gdiplus::FontFamily* pFontFamily;
	int found;
	Gdiplus::PrivateFontCollection privateFontCollection;
	privateFontCollection.AddFontFile(L".\\Fonts\\BAUHS93.ttf");
	pFontFamily = (Gdiplus::FontFamily*)malloc(sizeof(Gdiplus::FontFamily));
	privateFontCollection.GetFamilies(1, pFontFamily, &found);
	if (found > 0) {

		auto pPolice1 = std::make_unique<Gdiplus::Font>(pFontFamily, 26.0f,
			Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
		AddFont("regular", std::move(pPolice1));
		auto pPolice2 = std::make_unique<Gdiplus::Font>(pFontFamily, 40.0f,
			Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
		AddFont("big", std::move(pPolice2));
		auto pPolice3 = std::make_unique<Gdiplus::Font>(pFontFamily, 60.0f,
			Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
		AddFont("verybig", std::move(pPolice3));
	}
	free(pFontFamily);
	/*const Gdiplus::FontFamily oFamily(L"Bauhaus 93", nullptr);
	const Gdiplus::FontFamily oFamily2(L"Bauhaus 93", nullptr);*/
	
	const float width = static_cast<float>(MoteurWindows::GetInstance().GetDispositif()->GetLargeur());
	const float height = static_cast<float>(MoteurWindows::GetInstance().GetDispositif()->GetHauteur());
	originalHeight = height;
	originalWidth = width;
	UpdateSize(width, height);
	/*mesh->AjouterPanneau("Textures/UneTexture.dds",
		XMFLOAT3(20.0f,	RADIUS_PLANET + 1, 0.0f), 100, 100);*/

	/*AddUIText("miniMap", XMINT2(0, height / 3), XMINT2(width / 3, height / 3),
		XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_void);
	UpdateUIText("miniMap", std::wstring(L"."));*/
	AddUIImage("miniMap", XMINT2(height / 5.5-8, height / 5.5+8), XMINT2(16, 16), "Textures/upArrow.dds", f_void);
	AddUIBar("bar", XMINT2(width/2-150, 30), XMINT2(300, 20), "Textures/bar.dds", f_void);
	AddUIImage("skull", XMINT2(width / 2 - 150, 30), XMINT2(20, 20), "Textures/skull.dds", f_void);
	AddUIImage("car", XMINT2(width / 2 + 150, 30), XMINT2(40, 20), "Textures/car.dds", f_void);
	AddUIText("chrono", XMINT2(0, height-50), XMINT2(400, 50),
		XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::BOT, AlignmentCol::LEFT);
	AddUIText("speed", XMINT2(0, height), XMINT2(400, 50),
		XMINT4(255, 0, 0, 0), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::BOT, AlignmentCol::LEFT);
	AddUIImage("speedPanel", XMINT2(width - 200, height), XMINT2(200, 200), "Textures/speed.dds", f_void);
	AddUIImage("speedArrow", XMINT2(width - 200, height), XMINT2(200, 200), "Textures/speedArrow.dds", f_void);
	//AddUIImage("speedArrow", XMINT2(width - 200, height), XMINT2(200, 200), "Textures/uneTexture.dds", f_void);
	AddUIText("pauseButton", XMINT2(width - 40, 40), XMINT2(40, 40),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_pause);
	UpdateUIText("pauseButton", std::wstring(L"||"));
	AddUIText("backgroundPause", XMINT2(0, height), XMINT2(width, height),
		XMINT4(0, 255, 255, 255), XMINT4(64, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
	AddUIText("pauseMenu", XMINT2(width / 2 - 75, height / 2-100), XMINT2(150, 50),
		XMINT4(255, 0, 0, 0), XMINT4(80, 255, 255, 255), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
	UpdateUIText("pauseMenu", std::wstring(L"Pause"));
	AddUIText("resumeButton", XMINT2(width / 2 - 175, height / 2 + 50), XMINT2(150, 100),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_pause);
	UpdateUIText("resumeButton", std::wstring(L"Resume"));
	AddUIText("restartButton", XMINT2(width / 2 + 25, height / 2 + 50), XMINT2(150, 100),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_restart);
	UpdateUIText("restartButton", std::wstring(L"Restart"));
	AddUIText("quitButton", XMINT2(width / 2 - 175, height / 2 + 170), XMINT2(150, 100),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_quit);
	UpdateUIText("quitButton", std::wstring(L"Quit Game"));
	AddUIText("fullscreenButton", XMINT2(width / 2 + 25, height / 2 + 170), XMINT2(150, 100),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_fullscreen);
	UpdateUIText("fullscreenButton", std::wstring(L"Full Screen"));
	AddUIImage("soundBG", XMINT2(20, height / 2 + 100), XMINT2(50, 200), "Textures/soundBG.dds", f_void);
	AddUIText("soundPlus", XMINT2(20, height / 2 - 25), XMINT2(50, 50),
		XMINT4(255, 0, 0, 0), XMINT4(255, 255, 255, 255), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_volumeUp);
	UpdateUIText("soundPlus", std::wstring(L"+"));
	AddUIText("soundPlusDisabled", XMINT2(20, height / 2 - 25), XMINT2(50, 50),
		XMINT4(255, 128, 128, 128), XMINT4(255, 255, 255, 255), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
	UpdateUIText("soundPlusDisabled", std::wstring(L"+"));
	AddUIImage("sound", XMINT2(25, height/2+20), XMINT2(40, 40), "Textures/sound.dds", f_void);
	AddUIText("soundMinus", XMINT2(20, height / 2 + 75), XMINT2(50, 50),
		XMINT4(255, 0, 0, 0), XMINT4(255, 255, 255, 255), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_volumeDown);
	UpdateUIText("soundMinus", std::wstring(L"-"));
	AddUIText("soundMinusDisabled", XMINT2(20, height / 2 + 75), XMINT2(50, 50),
		XMINT4(255, 128, 128, 128), XMINT4(255, 255, 255, 255), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
	UpdateUIText("soundMinusDisabled", std::wstring(L"-"));
	//AddUIImage("patrice", XMINT2(width - 40, 40), XMINT2(40, 40), "Textures/uneTexture.dds", f_pause);
	AddUIImage("titlescreen", XMINT2(0, height), XMINT2(width, height), "Textures/TitleScreenv2.dds", f_void);
	AddUIText("titlescreenButton", XMINT2(width / 2 - 75, height / 2 + 125), XMINT2(150, 100),
		XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_play);
	UpdateUIText("titlescreenButton", std::wstring(L"PLAY"));
	AddUIImage("victoryscreen", XMINT2(0, height), XMINT2(width, height), "Textures/TitleScreenv2.dds", f_void);
	AddUIText("victoryscreenButton", XMINT2(width / 2 - 100, height / 2 + 175), XMINT2(200, 150),
		XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_restart);
	UpdateUIText("victoryscreenButton", std::wstring(L"PLAY\nAGAIN"));
	AddUIText("victoryscreenTimer", XMINT2(0, height - 50), XMINT2(width, 100),
		XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
	AddUIText("victoryscreenBestScore", XMINT2(0, height), XMINT2(width, 100),
		XMINT4(255, 128, 128, 128), XMINT4(0, 0, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
	AddUIText("victoryscreenNewBestScore", XMINT2(0, height), XMINT2(width, 100),
		XMINT4(255, 20, 255, 20), XMINT4(0, 0, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
	UpdateUIText("victoryscreenNewBestScore", std::wstring(L"New Best Score !"));
	UpdateUI();


	// Création de la minimap
	ChargeurOBJ chargeurPlanet;
	ChargeurOBJ chargeurMontagne111;
	ChargeurOBJ chargeurMontagne112;
	ChargeurOBJ chargeurMontagne121;
	ChargeurOBJ chargeurMontagne122;
	ChargeurOBJ chargeurMontagne211;
	ChargeurOBJ chargeurMontagne212;
	ChargeurOBJ chargeurMontagne221;
	ChargeurOBJ chargeurMontagne222;
	ChargeurOBJ chargeurRoche1;
	ChargeurOBJ chargeurRoche2;

	chargeurPlanet.Chargement(ParametresChargement{ "Planete.obj", ".\\modeles\\Global\\" });
	chargeurMontagne111.Chargement(ParametresChargement{ "ChaineMontagnes1-1-1.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });
	chargeurMontagne112.Chargement(ParametresChargement{ "ChaineMontagnes1-1-2.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });
	chargeurMontagne121.Chargement(ParametresChargement{ "ChaineMontagnes1-2-1.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });
	chargeurMontagne122.Chargement(ParametresChargement{ "ChaineMontagnes1-2-2.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });
	chargeurMontagne211.Chargement(ParametresChargement{ "ChaineMontagnes2-1-1.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });
	chargeurMontagne212.Chargement(ParametresChargement{ "ChaineMontagnes2-1-2.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });
	chargeurMontagne221.Chargement(ParametresChargement{ "ChaineMontagnes2-2-1.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });
	chargeurMontagne222.Chargement(ParametresChargement{ "ChaineMontagnes2-2-2.obj", ".\\modeles\\Global\\ChaineMontagnes\\" });
	chargeurRoche1.Chargement(ParametresChargement{ "BiomeFroid_BigRock.obj", ".\\modeles\\BiomeFroid\\Roches\\" });
	chargeurRoche2.Chargement(ParametresChargement{ "BiomeFroid_Avalanche.obj", ".\\modeles\\BiomeFroid\\Roches\\" });

	std::unique_ptr<MiniMapMesh> pPlanetDX = std::make_unique<MiniMapMesh>(chargeurPlanet);
	pPlanetDX->UpdateMatScaling(XMMatrixScaling((RADIUS_PLANET - 0.2f) / 6.5f, (RADIUS_PLANET - 0.2f) / 6.5f, (RADIUS_PLANET - 0.2f)/ 6.5f));
	std::unique_ptr<MiniMapMesh> pMontagne111 = std::make_unique<MiniMapMesh>(chargeurMontagne111);
	pMontagne111->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pMontagne112 = std::make_unique<MiniMapMesh>(chargeurMontagne112);
	pMontagne112->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pMontagne121 = std::make_unique<MiniMapMesh>(chargeurMontagne121);
	pMontagne121->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pMontagne122 = std::make_unique<MiniMapMesh>(chargeurMontagne122);
	pMontagne122->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pMontagne211 = std::make_unique<MiniMapMesh>(chargeurMontagne211);
	pMontagne211->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pMontagne212 = std::make_unique<MiniMapMesh>(chargeurMontagne212);
	pMontagne212->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pMontagne221 = std::make_unique<MiniMapMesh>(chargeurMontagne221);
	pMontagne221->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pMontagne222 = std::make_unique<MiniMapMesh>(chargeurMontagne222);
	pMontagne222->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pRoche1 = std::make_unique<MiniMapMesh>(chargeurRoche1);
	pRoche1->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	std::unique_ptr<MiniMapMesh> pRoche2 = std::make_unique<MiniMapMesh>(chargeurRoche2);
	pRoche2->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
	obstaclesMiniMap[new DirectXMeshObject(std::move(pMontagne111))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pMontagne112))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pMontagne121))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pMontagne122))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pMontagne211))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pMontagne212))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pMontagne221))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pMontagne222))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pPlanetDX))] = std::pair<int, int>(0, INT_MAX);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pRoche1))] = std::pair<int, int>(1, END_TURN_ROCHE);
	obstaclesMiniMap[new DirectXMeshObject(std::move(pRoche2))] = std::pair<int, int>(1, END_TURN_AVALANCHE);
}

void UIManager::HandleInputs() {
	UIManager::GetInstance().DetectHoverOnButton(InputManager::GetInstance()->mouseX, InputManager::GetInstance()->mouseY);

	if (InputManager::GetInstance()->ToucheRelachee(DIK_ESCAPE)) {
		f_pause();
	}
	if (InputManager::GetInstance()->ToucheRelachee(DIK_BACK) && MoteurWindows::GetInstance().GetGameState()==PAUSE) {
		f_restart();
	}
	if (InputManager::GetInstance()->is_leftbutton_released()) {
		auto& etatSouris = InputManager::GetInstance()->AncienEtatSouris();
		UIManager::GetInstance().DetectClickOnButton(InputManager::GetInstance()->mouseX, InputManager::GetInstance()->mouseY);
	}	// Est-il temps de rendre l’image ?
}

void UIManager::UpdateUI() {
	float skullX = width / 2 - 150*width/originalWidth + SpaceManager::GetInstance().GetPercent()*300 * width / originalWidth -10 * width / originalWidth;
	float skullY = 30*height/originalHeight;
	MoveUIObject("skull", skullX, skullY);
	float angle = -VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed()/50* 3*XM_PI/2 - 5*XM_PI/4;
	RotateUIObject("speedArrow", angle);
	for (auto& pair : uiObjects) {
		HideUIObject(pair.first);
	}
	int height = MoteurWindows::GetInstance().GetDispositif()->GetHauteur();
	MoveUIObject("miniMap", height / 5.5f - 8* (float)width/originalWidth, height / 5.5f + 8*(float)height/originalHeight);
	std::stringstream stream;
	stream << std::fixed << std::setprecision(3) << Chronometer::GetInstance().Elapsed();
	std::string s = stream.str();
	std::stringstream stream2;
	stream2 << std::fixed << std::setprecision(3) << MoteurWindows::GetInstance().GetBestScore();
	std::string s0 = stream2.str();
	switch (MoteurWindows::GetInstance().GetGameState())
	{
	case TITLESCREEN:
		ShowUIObject("titlescreen");
		ShowUIObject("titlescreenButton");
		break;
	case GAME:

		firstCallEndscreen = true;

		ShowUIObject("miniMap");
		ShowUIObject("bar");
		ShowUIObject("skull");
		ShowUIObject("car");
		ShowUIObject("speedPanel");
		ShowUIObject("speedArrow");
		ShowUIObject("pauseButton");
		ShowUIObject("speed");
		ShowUIObject("chrono");
		UpdateUIText("speed", std::to_wstring((int)abs(VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed() * 2)) + L" km/h");

		UpdateUIText("chrono", L"Elapsed Time : " + std::wstring(s.begin(), s.end()) + L" sec");
		//UpdateMiniMap();
		break;
	case PAUSE:

		firstCallEndscreen = true;

		ShowUIObject("miniMap");
		ShowUIObject("bar");
		ShowUIObject("skull");
		ShowUIObject("car");
		ShowUIObject("speedPanel");
		ShowUIObject("speedArrow");
		ShowUIObject("pauseButton");
		ShowUIObject("speed");
		ShowUIObject("chrono");
		ShowUIObject("pauseMenu");
		ShowUIObject("resumeButton");
		ShowUIObject("restartButton");
		ShowUIObject("soundBG");
		if (AudioManager::GetInstance().GetCurrentVolume() >= 6) { ShowUIObject("soundPlusDisabled"); }
		else { ShowUIObject("soundPlus"); }
		if (AudioManager::GetInstance().GetCurrentVolume() <= 0) { ShowUIObject("soundMinusDisabled"); }
		else { ShowUIObject("soundMinus"); }
		ShowUIObject("sound");
		ShowUIObject("quitButton");
		ShowUIObject("backgroundPause");
		ShowUIObject("fullscreenButton");
		if (MoteurWindows::GetInstance().GetFullScreenState()) {
			UpdateUIText("fullscreenButton", std::wstring(L"Windowed mode"));
		}
		else {
			UpdateUIText("fullscreenButton", std::wstring(L"Full Screen mode"));
		}
		break;
	case ENDSCREEN:

		ShowUIObject("victoryscreen");
		ShowUIObject("victoryscreenButton");
		ShowUIObject("victoryscreenTimer");
		UpdateUIText("victoryscreenTimer", L"Time : " + std::wstring(s.begin(), s.end()) + L" sec");

		if (Chronometer::GetInstance().Elapsed() < MoteurWindows::GetInstance().GetBestScore()) {
			ShowUIObject("victoryscreenBestScore");
			UpdateUIText("victoryscreenBestScore", L"Personal Best : " + std::wstring(s0.begin(), s0.end()) + L" sec");

			if (firstCallEndscreen) { 
				AudioManager::GetInstance().StopAllEvents();	
				firstCallEndscreen = false; 

				AudioManager::GetInstance().PlayLoadedEvent("event:/OST/Defeat");
				AudioManager::GetInstance().SetVolumeEvent("event:/OST/Defeat", AudioManager::GetInstance().PercentagetodB(AudioManager::GetInstance().GetCurrentVolume()));
			}

		}
		else {
			ShowUIObject("victoryscreenNewBestScore");

			if (firstCallEndscreen) { 
				AudioManager::GetInstance().StopAllEvents(); 
				firstCallEndscreen = false; 

				AudioManager::GetInstance().PlayLoadedEvent("event:/OST/NewRecord");
				AudioManager::GetInstance().SetVolumeEvent("event:/OST/NewRecord", AudioManager::GetInstance().PercentagetodB(AudioManager::GetInstance().GetCurrentVolume()));
			}
		}
		break;
	default:
		break;
	}
	
}

void UIManager::DetectClickOnButton(long x, long y) {
	auto w = width;
	auto h = height;
	for (auto& pair : uiObjects) {
		if (pair.second->IsPressed(static_cast<float>(x) / w, static_cast<float>(y) / h))
			pair.second->f();
	}
}
void UIManager::DetectHoverOnButton(long x, long y) {
	auto w = width;
	auto h = height;
	for (auto& pair : uiObjects) {
		if (pair.second->IsPressed(static_cast<float>(x) / w, static_cast<float>(y) / h)) {
			if (!pair.second->IsHovered() && pair.second->IsButton())
				pair.second->HoverAnimation();

		}
		else if (pair.second->IsHovered() && pair.second->IsButton()) {
			pair.second->RemoveHoverAnimation();

		}
	}
}

void UIManager::UpdateMiniMap() {
	CameraManager::GetInstance().GetLevelCamera()->Update();
	matViewProj = CameraManager::GetInstance().GetLevelCamera()->GetMatViewProj();
	camPosition = CameraManager::GetInstance().GetLevelCamera()->GetPosition();
	//MoteurWindows::GetInstance().GetDispositif()->ActiverDepthBuffer();
	if (!isDisplayed) return;
	int currentLevel = SpaceManager::GetInstance().GetCurrentLevel();
	for (auto& obstacle : obstaclesMiniMap) {
		auto gameObjet = obstacle.first;
		std::pair<int, int> turnInfos = obstacle.second;

		if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
			gameObjet->GetMesh()->Draw();
		}
	}
}

void UIManager::Render(){
	if (!isDisplayed) return;
	if (MoteurWindows::GetInstance().GetGameState() == PAUSE || MoteurWindows::GetInstance().GetGameState() == GAME)
		bar->Draw();
	mesh->Draw();

}
