#include "stdafx.h"
#include "UIManager.h"
#include "MoteurWindows.h"
#include <iomanip>
#include <sstream>
#include "UITexte.h"
#include "UIImage.h"
#include "AudioManager.h"

std::function<void()> f_void = []() {};
std::function<void()> f_pause = []() {
	switch (MoteurWindows::GetInstance().GetGameState()) {
	case GAME:
		MoteurWindows::GetInstance().SetGameState(PAUSE);
		Chronometer::GetInstance().Pause();
		break;
	case PAUSE:
		MoteurWindows::GetInstance().SetGameState(GAME);
		Chronometer::GetInstance().Resume();
		break;
	default:
		break;
	}
	};
std::function<void()> f_restart = []() {
	CameraManager::GetInstance().ResetToThirdPersonCamera();
	SpaceManager::GetInstance().RestartGame();
	MoteurWindows::GetInstance().SetGameState(GAME);
	//AudioManager::GetInstance().PlayEvent("event:/Vehicles/Music"); 
	};
std::function<void()> f_quit = []() {
	MoteurWindows::GetInstance().Quit();
	};
std::function<void()> f_fullscreen = []() {
	MoteurWindows::GetInstance().ChangeFullScreen();
	};
std::function<void()> f_play = []() {
	MoteurWindows::GetInstance().SetGameState(GAME);
	Chronometer::GetInstance().Start();
	AudioManager::GetInstance().StopAllChannels();
	
	//AudioManager::GetInstance().PlayEvent("event:/Vehicles/Music");
	//AudioManager::GetInstance().PlayEvent("event:/Vehicles/Car Engine");
	};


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

void UIManager::AddUIImage(std::string id, XMINT2 position, XMINT2 size, std::string texture, std::function<void()>& _f) {
	int key = mesh->AjouterSprite(texture, position.x, position.y, size.x, size.y);

	uiObjects.insert(std::pair{ id, new UIImage(
		XMFLOAT2(static_cast<float>(position.x) / width, static_cast<float>(position.y) / height),
		XMFLOAT2(static_cast<float>(size.x) / width, static_cast<float>(size.y) / height), key, _f) });
}

void UIManager::Init() {

	//======================================================================= UI ==========================================================================
	// Création d’un objet sprite
	// Création de l’afficheur de sprites et ajout des sprites
	std::unique_ptr<AfficheurSprite> pAfficheurSprite = std::make_unique<AfficheurSprite>();
	/*pAfficheurSprite->AjouterSprite("Textures/Transparent.dds", 200, 400);
	pAfficheurSprite->AjouterSprite("Textures/uneTexture.dds", 500, 500, 100, 100);
	pAfficheurSprite->AjouterSprite("Textures/uneTexture.dds", 800, 200, 100, 100);*/
	AfficheurTexte::Init();
	SetMesh(std::move(pAfficheurSprite));
	const Gdiplus::FontFamily oFamily(L"Bauhaus 93", nullptr);
	const Gdiplus::FontFamily oFamily2(L"Bauhaus 93", nullptr);
	auto pPolice1 = std::make_unique<Gdiplus::Font>(&oFamily, 26.0f,
		Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
	AddFont("regular", std::move(pPolice1));
	auto pPolice2 = std::make_unique<Gdiplus::Font>(&oFamily2, 40.0f,
		Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
	AddFont("big", std::move(pPolice2));
	auto pPolice3 = std::make_unique<Gdiplus::Font>(&oFamily2, 60.0f,
		Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
	AddFont("verybig", std::move(pPolice3));
	
	const float width = static_cast<float>(MoteurWindows::GetInstance().GetDispositif()->GetLargeur());
	const float height = static_cast<float>(MoteurWindows::GetInstance().GetDispositif()->GetHauteur());
	UpdateSize(width, height);
	AddUIText("chrono", XMINT2(0, 100), XMINT2(400, 50),
		XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::TOP, AlignmentCol::LEFT, f_void);
	AddUIText("speed", XMINT2(0, 50), XMINT2(400, 50),
		XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::TOP, AlignmentCol::LEFT, f_void);
	AddUIText("pauseButton", XMINT2(width - 40, 40), XMINT2(40, 40),
		XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_pause);
	UpdateUIText("pauseButton", std::wstring(L"||"));
	AddUIText("backgroundPause", XMINT2(0, height), XMINT2(width, height),
		XMINT4(0, 255, 255, 255), XMINT4(64, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_void);
	AddUIText("pauseMenu", XMINT2(width / 2 - 75, height / 2-100), XMINT2(150, 50),
		XMINT4(255, 0, 0, 0), XMINT4(80, 255, 255, 255), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_void);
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
	//AddUIImage("patrice", XMINT2(width - 40, 40), XMINT2(40, 40), "Textures/uneTexture.dds", f_pause);
	AddUIImage("titlescreen", XMINT2(0, height), XMINT2(width, height), "Textures/titleScreen.dds", f_void);
	AddUIText("titlescreenButton", XMINT2(width / 2 - 75, height / 2 + 175), XMINT2(150, 100),
		XMINT4(255, 0, 0, 0), XMINT4(0, 0, 0, 0), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_play);
	UpdateUIText("titlescreenButton", std::wstring(L"PLAY"));
	AddUIImage("victoryscreen", XMINT2(0, height), XMINT2(width, height), "Textures/VictoryScreen.dds", f_void);
	AddUIText("victoryscreenButton", XMINT2(width / 2 - 175, height / 2 + 175), XMINT2(350, 100),
		XMINT4(255, 0, 0, 0), XMINT4(0, 0, 0, 0), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_restart);
	UpdateUIText("victoryscreenButton", std::wstring(L"PLAY AGAIN"));
	AddUIText("victoryscreenTimer", XMINT2(width / 2 - 250, height), XMINT2(500, 100),
		XMINT4(255, 0, 0, 0), XMINT4(0, 0, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_void);
	UpdateUI();

	// Création de la minimap
	ChargeurOBJ chargeurPlanet;
	chargeurPlanet.Chargement(ParametresChargement{ "planetTexturedFlat.obj", ".\\modeles\\Global\\" });

	std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet);
	pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 0.2f, RADIUS_PLANET - 0.2f, RADIUS_PLANET - 0.2f));
	miniMapObject = new DirectXMeshObject(std::move(pPlanetDX));
}

void UIManager::HandleInputs() {

	if (InputManager::GetInstance()->ToucheRelachee(DIK_ESCAPE)) {
		f_pause();
	}
	if (InputManager::GetInstance()->ToucheRelachee(DIK_BACK) && MoteurWindows::GetInstance().GetGameState()==PAUSE) {
		f_restart();
	}
	if (InputManager::GetInstance()->is_leftbutton_released()) {
		auto& etatSouris = InputManager::GetInstance()->AncienEtatSouris();
		UIManager::GetInstance().DetectClickOnButton(InputManager::GetInstance()->mouseX, InputManager::GetInstance()->mouseY, 0);
	}	// Est-il temps de rendre l’image ?
}

void UIManager::UpdateUI() {
	for (auto& pair : uiObjects) {
		HideUIObject(pair.first);
	}
	std::stringstream stream;
	stream << std::fixed << std::setprecision(3) << Chronometer::GetInstance().Elapsed();
	std::string s = stream.str();
	switch (MoteurWindows::GetInstance().GetGameState())
	{
	case TITLESCREEN:
		ShowUIObject("titlescreen");
		ShowUIObject("titlescreenButton");
		break;
	case GAME:
		ShowUIObject("pauseButton");
		ShowUIObject("speed");
		ShowUIObject("chrono");
		UpdateUIText("speed", std::to_wstring((int)abs(VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed())) + L" km/h");

		UpdateUIText("chrono", L"Elapsed Time : " + std::wstring(s.begin(), s.end()) + L" sec");
		//UpdateMiniMap();
		break;
	case PAUSE:
		ShowUIObject("pauseButton");
		ShowUIObject("speed");
		ShowUIObject("chrono");
		ShowUIObject("pauseMenu");
		ShowUIObject("resumeButton");
		ShowUIObject("restartButton");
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
		break;
	default:
		break;
	}
	
}

void UIManager::DetectClickOnButton(long x, long y, long z) {
	auto w = width;
	auto h = height;
	for (auto& pair : uiObjects) {
		if (pair.second->IsPressed(static_cast<float>(x) / w, static_cast<float>(y) / h))
			pair.second->f();
	}
}

void UIManager::UpdateMiniMap() {

	PxRigidBody* vehicule = VehicleManager::GetInstance().GetVehicle()->GetRigidDynamic();

	const PxVec3 b0 = vehicule->getGlobalPose().q.getBasisVector0();
	const PxVec3 b1 = vehicule->getGlobalPose().q.getBasisVector1();
	const PxVec3 b2 = vehicule->getGlobalPose().q.getBasisVector2();
	auto vecPos = vehicule->getGlobalPose().p + vehicule->getGlobalPose().q.rotate(PxVec3(0.0f, Y_DIFF_LEVEL, Z_DIFF_LEVEL));
	auto mat = PxMat33(b0, b2, -b1);
	auto transform = PxTransform(vecPos, PxQuat(mat));
	float xPos = -transform.p.x, yPos = transform.p.y, zPos = transform.p.z;
	camPosition = XMVectorSet(xPos, yPos, zPos, 1.0f);
	float xDir = -transform.q.getBasisVector2().x, yDir = transform.q.getBasisVector2().y, zDir = transform.q.getBasisVector2().z;
	XMVECTOR posCam = XMVectorSet(xPos, yPos, zPos, 1.0f);
	XMVECTOR dirCam = XMVectorSet(-transform.q.getBasisVector1().x, transform.q.getBasisVector1().y, transform.q.getBasisVector1().z, 1.0f);
	XMVECTOR upCam = XMVectorSet(xDir, yDir, zDir, 1.0f);

	// Matrice de la vision
	auto pMatView = XMMatrixLookAtLH(posCam, posCam + dirCam, upCam);

	float halfWidth = width / RATIO_WIDTH;
	float halfHeight = height / RATIO_HEIGHT;
	auto pMatProj = XMMatrixOrthographicOffCenterLH(-halfWidth, halfWidth, -halfHeight, halfHeight, PLAN_RAPPROCHE, PLAN_ELOIGNE);
	// Recalculer matViewProj
	matViewProj = (pMatView) * (pMatProj);

	miniMapObject->GetMesh()->DrawMiniMap();
}