#include "stdafx.h"
#include "UI/UIManager.h"

#include "Audio/AudioManager.h"
#include "Camera/CameraType.h"
#include "Core/WindowsEngine.h"
#include "Gameplay/BonusMalusManager.h"
#include "MeshObject/MiniMapMesh.h"
#include "Resources/OBJLoader.h"
#include "UI/functions.h"
#include "UI/TextRenderer.h"
#include "UI/UIImage.h"
#include "UI/UIText.h"
#include "Utils/Chronometer.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <gdiplus.h>

#include <chrono>
#include <climits>
#include <cstdlib>
#include <format>
#include <functional>
#include <map>
#include <memory>
#include <string>

using namespace DirectX;

namespace RocketRace
{
	void UIManager::AddUIText(std::string id, XMINT2 position, XMINT2 size, XMINT4 newBrushColor, XMINT4 newBackgroundColor, std::string fontId, AlignmentLine alignmentLine, AlignmentCol alignmentCol, const std::function<void()>& action) {

		auto text = std::make_unique<TextRenderer>(WindowsEngine::GetInstance().GetDevice(), size.x, size.y, fonts[fontId].get(), newBrushColor, newBackgroundColor); 
		text->Align(alignmentLine, alignmentCol);
		
		const size_t key = mesh->AddSpriteText(text->GetTextureView(), position.x, position.y);
		const XMFLOAT2 textPos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 textSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiObjects.try_emplace(id, std::make_unique<UIText>(std::move(text), textPos, textSize, newBrushColor, newBackgroundColor, key, action));
	}

	void UIManager::AddUIImage(std::string id, XMINT2 position, XMINT2 size, std::string texture, const std::function<void()>& action) {
		const size_t key = mesh->AddSprite(texture, position.x, position.y, size.x, size.y);
		const XMFLOAT2 imagePos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 imageSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiObjects.try_emplace(id, std::make_unique<UIImage>(imagePos, imageSize, key, action));
	}
	void UIManager::AddUIBar(std::string id, XMINT2 position, XMINT2 size, std::string texture, const std::function<void()>& action) {
		const size_t key = bar->AddSprite(texture, position.x, position.y, size.x, size.y);
		const XMFLOAT2 bartPos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 barSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiBars.try_emplace(id, std::make_unique<UIImage>(bartPos, barSize, key, action));
	}

	void UIManager::Init() {
		//======================================================================= UI ==========================================================================
		// Création d’un objet sprite
		// Création de l’afficheur de sprites et ajout des sprites
		// Initialisation de l'afficheur de texte
		std::unique_ptr<SpriteRenderer> spriteRenderer = std::make_unique<SpriteRenderer>();
		TextRenderer::Init();
		SetMesh(std::move(spriteRenderer));

		// Récupération de la police
		int found;
		fontCollection = std::make_unique<Gdiplus::PrivateFontCollection>();	// Après TextRenderer::Init() : GDI+ doit être démarré
		fontCollection->AddFontFile(DataPath(L"Fonts/BAUHS93.ttf").c_str());
		Gdiplus::FontFamily fontFamily;
		fontCollection->GetFamilies(1, &fontFamily, &found);

		if (found > 0) {
			auto font1 = std::make_unique<Gdiplus::Font>(&fontFamily, 26.0f,
				Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont("regular", std::move(font1));
			auto font2 = std::make_unique<Gdiplus::Font>(&fontFamily, 40.0f,
				Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont("big", std::move(font2));
			auto font3 = std::make_unique<Gdiplus::Font>(&fontFamily, 60.0f,
				Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont("verybig", std::move(font3));
			auto font4 = std::make_unique<Gdiplus::Font>(&fontFamily, 100.0f,
				Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont("gigantic", std::move(font4));
		}

		// Initialisation de la taille de la fenêtre
		originalWidth = WindowsEngine::GetInstance().GetDevice()->GetWidth();
		originalHeight = WindowsEngine::GetInstance().GetDevice()->GetHeight();
		UpdateSize(originalWidth, originalHeight);

		// Creation de la barre
		std::unique_ptr<SpriteRenderer> spriteRenderer2 = std::make_unique<SpriteRenderer>("Bar");
		bar = std::move(spriteRenderer2);
		AddUIBar("stormBar", XMINT2(width / 2 - 150, 30), XMINT2(300, 20), DataPath("Textures/bar.dds")); 
		AddUIImage("skull", XMINT2(width / 2 - 150, 30), XMINT2(20, 20), DataPath("Textures/skull.dds"));
		AddUIImage("car", XMINT2(width / 2 + 150, 30), XMINT2(40, 20), DataPath("Textures/car.dds"));

		//Affichage des Bonus/Malus
		AddUIBar("resizeBar", XMINT2(width - 220, 95), XMINT2(200, 20), DataPath("Textures/barSmall.dds"));
		AddUIImage("resize", XMINT2(width - 260, 100), XMINT2(30, 30), DataPath("Textures/resize.dds"));
		AddUIBar("pixelisationBar", XMINT2(width - 220, 135), XMINT2(200, 20), DataPath("Textures/barSmall.dds"));
		AddUIImage("pixelisation", XMINT2(width - 260, 140), XMINT2(30, 30), DataPath("Textures/pixelize.dds"));
		AddUIBar("rainbowOutlineBar", XMINT2(width - 220, 175), XMINT2(200, 20), DataPath("Textures/barSmall.dds"));
		AddUIImage("rainbowOutline", XMINT2(width - 260, 180), XMINT2(30, 30), DataPath("Textures/colorDark.dds"));
		AddUIBar("nightBar", XMINT2(width - 220, 215), XMINT2(200, 20), DataPath("Textures/barSmall.dds"));
		AddUIImage("night", XMINT2(width - 260, 220), XMINT2(30, 30), DataPath("Textures/Night.dds"));

		// Flèche sur la minimap
		AddUIImage("miniMap", XMINT2(height * 2 / 11 - 8, height * 2 / 11 + 8), XMINT2(16, 16), DataPath("Textures/upArrow.dds"));

		//Compte a rebourd
		AddUIText("countdown", XMINT2(width / 2 - 75, height / 2 + 75), XMINT2(150, 150),
			XMINT4(255, 255, 0, 0), XMINT4(0, 255, 255, 255), "gigantic", AlignmentLine::Center, AlignmentCol::Center);

		// Informations
		AddUIText("chrono", XMINT2(0, height-50), XMINT2(400, 50),
			XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::Bottom, AlignmentCol::Left);
		AddUIText("speed", XMINT2(0, height), XMINT2(400, 50),
			XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::Bottom, AlignmentCol::Left);

		// Compteur de vitesse - Dysfonctionnel
		AddUIImage("speedPanel", XMINT2(width - 200, height), XMINT2(200, 200), DataPath("Textures/speed.dds"));
		AddUIImage("speedArrow", XMINT2(width - 200, height), XMINT2(200, 200), DataPath("Textures/speedArrow.dds"));

		// **** PAUSE ****
		// Bouton pause
		AddUIText("pauseButton", XMINT2(width - 40, 40), XMINT2(40, 40),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::Center, AlignmentCol::Center, pauseAction);
		UpdateUIText("pauseButton", std::wstring(L"||"));

		// Fond semi transparent
		AddUIText("backgroundPause", XMINT2(0, height), XMINT2(width, height),
			XMINT4(0, 255, 255, 255), XMINT4(64, 0, 0, 0), "regular", AlignmentLine::Center, AlignmentCol::Center);

		// Menu pause
		AddUIText("pauseMenu", XMINT2(width / 2 - 75, height / 2-100), XMINT2(150, 50),
			XMINT4(255, 0, 0, 0), XMINT4(80, 255, 255, 255), "big", AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText("pauseMenu", std::wstring(L"Pause"));
		AddUIText("resumeButton", XMINT2(width / 2 - 175, height / 2 + 50), XMINT2(150, 100),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::Center, AlignmentCol::Center, pauseAction);
		UpdateUIText("resumeButton", std::wstring(L"Resume"));
		AddUIText("restartButton", XMINT2(width / 2 + 25, height / 2 + 50), XMINT2(150, 100),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::Center, AlignmentCol::Center, restartAction);
		UpdateUIText("restartButton", std::wstring(L"Restart"));
		AddUIText("quitButton", XMINT2(width / 2 - 175, height / 2 + 170), XMINT2(150, 100),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::Center, AlignmentCol::Center, quitAction);
		UpdateUIText("quitButton", std::wstring(L"Quit Game"));
		AddUIText("fullscreenButton", XMINT2(width / 2 + 25, height / 2 + 170), XMINT2(150, 100),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::Center, AlignmentCol::Center, fullScreenAction);
		UpdateUIText("fullscreenButton", std::wstring(L"Full Screen"));

		// Réglages son
		AddUIImage("soundBG", XMINT2(width-70, height / 2 + 160), XMINT2(50, 200), DataPath("Textures/soundBG.dds"));
		AddUIText("soundPlus", XMINT2(width - 70, height / 2 +35), XMINT2(50, 50),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 255, 255), "big", AlignmentLine::Center, AlignmentCol::Center, volumeUpAction);
		UpdateUIText("soundPlus", std::wstring(L"+"));
		AddUIText("soundPlusDisabled", XMINT2(width - 70, height / 2 + 35), XMINT2(50, 50),
			XMINT4(255, 128, 128, 128), XMINT4(255, 255, 255, 255), "big", AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText("soundPlusDisabled", std::wstring(L"+"));
		AddUIImage("sound", XMINT2(width - 65, height/2+80), XMINT2(40, 40), DataPath("Textures/sound.dds"));
		AddUIText("soundMinus", XMINT2(width - 70, height / 2 + 135), XMINT2(50, 50),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 255, 255), "verybig", AlignmentLine::Center, AlignmentCol::Center, volumeDownAction);
		UpdateUIText("soundMinus", std::wstring(L"-"));
		AddUIText("soundMinusDisabled", XMINT2(width - 70, height / 2 + 135), XMINT2(50, 50),
			XMINT4(255, 128, 128, 128), XMINT4(255, 255, 255, 255), "verybig", AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText("soundMinusDisabled", std::wstring(L"-"));

		//Ecran titre
		AddUIImage("titlescreen", XMINT2(0, height), XMINT2(width, height), DataPath("Textures/NewTitleScreen.dds"));
		AddUIText("titlescreenButton", XMINT2(300, height - 125), XMINT2(150, 100),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0), "verybig", AlignmentLine::Center, AlignmentCol::Center, playAction);
		UpdateUIText("titlescreenButton", std::wstring(L"PLAY"));

		//Ecran de fin
		AddUIImage("victoryscreen", XMINT2(0, height), XMINT2(width, height), DataPath("Textures/NewLostscreen.dds"));
		AddUIText("victoryscreenText", XMINT2(width - 550, height / 2-100), XMINT2(400, 100),
			XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), "verybig", AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText("victoryscreenText", std::wstring(L"Game Over"));
		AddUIText("victoryscreenButton", XMINT2(width - 450, height / 2 + 75), XMINT2(200, 150),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0), "big", AlignmentLine::Center, AlignmentCol::Center, restartAction);
		UpdateUIText("victoryscreenButton", std::wstring(L"PLAY\nAGAIN"));
		AddUIText("victoryscreenTimer", XMINT2(width - 700, height - 150), XMINT2(700, 100),
			XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), "big", AlignmentLine::Center, AlignmentCol::Center);
		AddUIText("victoryscreenBestScore", XMINT2(width - 700, height-100), XMINT2(700, 100),
			XMINT4(255, 128, 128, 128), XMINT4(0, 0, 0, 0), "big", AlignmentLine::Center, AlignmentCol::Center);
		AddUIText("victoryscreenNewBestScore", XMINT2(width - 700, height - 100), XMINT2(700, 100),
			XMINT4(255, 20, 255, 20), XMINT4(0, 0, 0, 0), "big", AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText("victoryscreenNewBestScore", std::wstring(L"New Best Score !"));

		UpdateUI();

		//mise à jour de la texture du temps de demi tour
		timeHalfTurnText = std::make_unique<TextRenderer>(WindowsEngine::GetInstance().GetDevice(), 800, 400,
			fonts["gigantic"].get(), XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0));
		timeHalfTurn = 0.0f;
		timeHalfTurnText->Align(AlignmentLine::Center, AlignmentCol::Center);

		// Création de la minimap
		OBJLoader loaderPlanet;
		OBJLoader loaderMountain111;
		OBJLoader loaderMountain112;
		OBJLoader loaderMountain121;
		OBJLoader loaderMountain122;
		OBJLoader loaderMountain211;
		OBJLoader loaderMountain212;
		OBJLoader loaderMountain221;
		OBJLoader loaderMountain222;
		OBJLoader loaderRock1;
		OBJLoader loaderRock2;
		OBJLoader loaderLava;

		//Importation des montagnes, de la planète et des objets temporaires
		loaderPlanet.Load(LoadParams{ "Planete.obj", DataPath("Models/Global/") });
		loaderMountain111.Load(LoadParams{ "ChaineMontagnes1-1-1.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain112.Load(LoadParams{ "ChaineMontagnes1-1-2.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain121.Load(LoadParams{ "ChaineMontagnes1-2-1.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain122.Load(LoadParams{ "ChaineMontagnes1-2-2.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain211.Load(LoadParams{ "ChaineMontagnes2-1-1.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain212.Load(LoadParams{ "ChaineMontagnes2-1-2.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain221.Load(LoadParams{ "ChaineMontagnes2-2-1.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain222.Load(LoadParams{ "ChaineMontagnes2-2-2.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderRock1.Load(LoadParams{ "BiomeFroid_BigRock.obj", DataPath("Models/BiomeFroid/Roches/") });
		loaderRock2.Load(LoadParams{ "BiomeFroid_Avalanche.obj", DataPath("Models/BiomeFroid/Roches/") });
		loaderLava.Load(LoadParams{ "BiomeChaud_Lave.obj", DataPath("Models/BiomeChaud/DeathZones/Lave/") });

		// Mise à jour de la scale des objets de la minimap
		std::unique_ptr<MiniMapMesh> planetDX = std::make_unique<MiniMapMesh>(loaderPlanet);
		planetDX->UpdateMatScaling(XMMatrixScaling((RADIUS_PLANET - 0.2f) / 6.5f, (RADIUS_PLANET - 0.2f) / 6.5f, (RADIUS_PLANET - 0.2f)/ 6.5f));
		std::unique_ptr<MiniMapMesh> mountain111 = std::make_unique<MiniMapMesh>(loaderMountain111);
		mountain111->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> mountain112 = std::make_unique<MiniMapMesh>(loaderMountain112);
		mountain112->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> mountain121 = std::make_unique<MiniMapMesh>(loaderMountain121);
		mountain121->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> mountain122 = std::make_unique<MiniMapMesh>(loaderMountain122);
		mountain122->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> mountain211 = std::make_unique<MiniMapMesh>(loaderMountain211);
		mountain211->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> mountain212 = std::make_unique<MiniMapMesh>(loaderMountain212);
		mountain212->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> mountain221 = std::make_unique<MiniMapMesh>(loaderMountain221);
		mountain221->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> mountain222 = std::make_unique<MiniMapMesh>(loaderMountain222);
		mountain222->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> rock1 = std::make_unique<MiniMapMesh>(loaderRock1);
		rock1->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> rock2 = std::make_unique<MiniMapMesh>(loaderRock2);
		rock2->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));
		std::unique_ptr<MiniMapMesh> lava = std::make_unique<MiniMapMesh>(loaderLava);
		lava->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));

		// Ajout des tours ou l'objet est présent
		obstaclesMiniMap.emplace_back(std::move(mountain111),	std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(mountain112),	std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(mountain121),	std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(mountain122),	std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(mountain211),	std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(mountain212),	std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(mountain221),	std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(mountain222),	std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(planetDX),		std::pair<int, int>(0, INT_MAX));
		obstaclesMiniMap.emplace_back(std::move(rock1),		std::pair<int, int>(1, END_TURN_ROCK));
		obstaclesMiniMap.emplace_back(std::move(rock2),		std::pair<int, int>(1, END_TURN_AVALANCHE));
		obstaclesMiniMap.emplace_back(std::move(lava),			std::pair<int, int>(3, INT_MAX));
	}

	void UIManager::HandleInputs() {
		if (!isDisplayed) return;
		UIManager::GetInstance().DetectHoverOnButton(InputManager::GetInstance().mouseX, InputManager::GetInstance().mouseY);

		if (InputManager::GetInstance().IsKeyReleased(DIK_ESCAPE)) {
			pauseAction();
		}
		if (InputManager::GetInstance().IsKeyReleased(DIK_BACK) && WindowsEngine::GetInstance().GetGameState() == GameState::Pause) {
			restartAction();
		}
		if (InputManager::GetInstance().IsLeftButtonReleased()) {
			UIManager::GetInstance().DetectClickOnButton(InputManager::GetInstance().mouseX, InputManager::GetInstance().mouseY);
		}	// Est-il temps de rendre l’image ?
	}

	void UIManager::UpdateBonusMalusUI() {
		std::multimap<int, std::string> map;
		if (BonusMalusManager::GetInstance().GetResizeTime() > 0) map.insert(std::pair{ BonusMalusManager::GetInstance().GetResizeTime(), "resize" });
		if (BonusMalusManager::GetInstance().GetPixelationTime() > 0) map.insert(std::pair{ BonusMalusManager::GetInstance().GetPixelationTime(), "pixelisation" });
		if (BonusMalusManager::GetInstance().GetRainbowOutlineTime() > 0) map.insert(std::pair{ BonusMalusManager::GetInstance().GetRainbowOutlineTime(), "rainbowOutline" });
		if (BonusMalusManager::GetInstance().GetNightTime() > 0) map.insert(std::pair{ BonusMalusManager::GetInstance().GetNightTime(), "night" });

		int n = 0;
		for (auto& pair : map) {
			MoveUIObject(pair.second, width - 50 * ScaleX(), (100 + n * 40) * ScaleY());
			MoveUIBar(pair.second + "Bar", width - 260 * ScaleX(), (95 + n * 40) * ScaleY());
			n++;
			if (pair.second == "resize")
			{
				UpdateUIBar(pair.second + "Bar", static_cast<float>(pair.first) / RESIZE_DURATION);
			}
			else
			{
				UpdateUIBar(pair.second + "Bar", static_cast<float>(pair.first) / BONUS_MALUS_DURATION);
			}
			ShowUIBar(pair.second + "Bar");
			ShowUIObject(pair.second);

		}

	}

	void UIManager::UpdateUI() {
		//Coordonées du crâne sur la barre
		const float skullX = width / 2.0f + (SpaceManager::GetInstance().GetPercent() * 300.0f - 160.0f) * ScaleX();
		const float skullY = 30 * ScaleY();
		MoveUIObject("skull", skullX, skullY);

		//Rotation de l'aguille du compteur de vitesse
		const float angle = -VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed()/50* 3*XM_PI/2 - 5*XM_PI/4;
		RotateUIObject("speedArrow", angle);
		for (auto& pair : uiObjects) {
			HideUIObject(pair.first);
		}
		for (auto& pair : uiBars) {
			HideUIBar(pair.first);
		}

		//Coordonées de la flèche sur la minimap
		const int windowHeight = WindowsEngine::GetInstance().GetDevice()->GetHeight();
		MoveUIObject("miniMap", windowHeight / 5.5f - 8 * ScaleX(), windowHeight / 5.5f + 8 * ScaleY());

		if (CameraManager::GetInstance().GetCurrentCameraType() == CameraType::FirstPerson) {
			UpdateUITextColor("speed", XMINT4(255, 0, 0, 0));
			UpdateUITextColor("chrono", XMINT4(255, 0, 0, 0));
		}
		else {
			UpdateUITextColor("speed", XMINT4(255, 255, 255, 255));
			UpdateUITextColor("chrono", XMINT4(255, 255, 0, 0));
		}

		switch (WindowsEngine::GetInstance().GetGameState())
		{
		case GameState::TitleScreen: //Affichage de l'écran titre
			ShowUIObject("titlescreen");
			ShowUIObject("titlescreenButton");

			AudioManager::GetInstance().SetGameScreen(false);
			countdown = std::chrono::duration<float>(3);
			startTime = std::chrono::high_resolution_clock::time_point();
			break;
		case GameState::Countdown:
			if (startTime == std::chrono::high_resolution_clock::time_point()) {
				startTime = std::chrono::high_resolution_clock::now();
				SpaceManager::GetInstance().Update();				// On met à jour la scène
			}
			countdown = startTime - std::chrono::high_resolution_clock::now() + std::chrono::duration<float>(3.5);
			if (countdown.count() >= 1.0) {
				isFirstEndScreenCall = true;

				ShowUIObject("miniMap");
				/*int n = SpaceManager::GetInstance().GetPercent();
				UpdateUIBar("stormBar", SpaceManager::GetInstance().GetPercent());
				ShowUIBar("stormBar");
				ShowUIObject("skull");
				ShowUIObject("car");*/

				//UpdateBonusMalusUI();


				/*ShowUIObject("pauseButton");

				ShowUIObject("speed");
				ShowUIObject("chrono");
				UpdateUIText("speed", std::to_wstring((int)abs(VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed() * 2)) + L" km/h");

				UpdateUIText("chrono", L"Elapsed Time : " + std::wstring(s.begin(), s.end()) + L" sec");
				*/
				UpdateUIText("countdown", std::format(L"{:.0f}", countdown.count()));
				ShowUIObject("countdown");
				break;
			}
			else {
				WindowsEngine::GetInstance().SetGameState(GameState::Game);
				Chronometer::GetInstance().Start();
				AudioManager::GetInstance().OnPlay(false);
				CameraManager::GetInstance().GetCurrentVehicleCamera()->SetCamSpeed(0.15f);
			}
			[[fallthrough]];	// Fin du compte à rebours : on affiche l'UI de jeu dès cette image
		case GameState::Game: //Affichage de l'UI en jeu

			isFirstEndScreenCall = true;

			ShowUIObject("miniMap");

			UpdateUIBar("stormBar", SpaceManager::GetInstance().GetPercent());
			ShowUIBar("stormBar");
			ShowUIObject("skull");
			ShowUIObject("car");

			UpdateBonusMalusUI();

			ShowUIObject("pauseButton");

			ShowUIObject("speed");
			ShowUIObject("chrono");
			UpdateUIText("speed", std::to_wstring(static_cast<int>(std::abs(VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed() * 2))) + L" km/h");

			UpdateUIText("chrono",std::format(L"Elapsed Time : {:.3f} sec", Chronometer::GetInstance().Elapsed()));

			AudioManager::GetInstance().SetGameScreen(true);

			break;
		case GameState::Pause: //Affichage de l'UI de pause et de l'UI en jeu

			isFirstEndScreenCall = true;

			ShowUIObject("miniMap");

			UpdateUIBar("stormBar", SpaceManager::GetInstance().GetPercent());
			ShowUIBar("stormBar");
			ShowUIObject("skull");
			ShowUIObject("car");

			UpdateBonusMalusUI();

			ShowUIObject("pauseButton");

			ShowUIObject("speed");
			ShowUIObject("chrono");

			ShowUIObject("pauseMenu");
			ShowUIObject("resumeButton");
			ShowUIObject("restartButton");
			ShowUIObject("quitButton");
			ShowUIObject("backgroundPause");
			ShowUIObject("fullscreenButton");
			if (WindowsEngine::GetInstance().IsFullScreen()) {
				UpdateUIText("fullscreenButton", std::wstring(L"Windowed mode"));
			}
			else {
				UpdateUIText("fullscreenButton", std::wstring(L"Full Screen mode"));
			}

			ShowUIObject("soundBG");
			if (AudioManager::GetInstance().GetCurrentVolume() >= 6) { ShowUIObject("soundPlusDisabled"); }
			else { ShowUIObject("soundPlus"); }
			if (AudioManager::GetInstance().GetCurrentVolume() <= 0) { ShowUIObject("soundMinusDisabled"); }
			else { ShowUIObject("soundMinus"); }
			ShowUIObject("sound");

			AudioManager::GetInstance().SetVolumeEvent("event:/DistanceSounds/Storm", -80.0f);
			AudioManager::GetInstance().SetVolumeEvent("event:/DistanceSounds/Heart", -80.0f);
			AudioManager::GetInstance().SetVolumeEvent("event:/DistanceSounds/Thunder", -80.0f);
			AudioManager::GetInstance().SetGameScreen(false);

			break;
		case GameState::EndScreen: //Affichage de l'écran de fin

			ShowUIObject("victoryscreen");
			ShowUIObject("victoryscreenText");
			ShowUIObject("victoryscreenButton");
			ShowUIObject("victoryscreenTimer");
			UpdateUIText("victoryscreenTimer", std::format(L"Time : {:.3f} sec", Chronometer::GetInstance().Elapsed()));

			if (Chronometer::GetInstance().Elapsed() < WindowsEngine::GetInstance().GetBestScore()) {
				ShowUIObject("victoryscreenBestScore");
				UpdateUIText("victoryscreenBestScore", std::format(L"Personal Best : {:.3f} sec", WindowsEngine::GetInstance().GetBestScore()));

				if (isFirstEndScreenCall) { 
					AudioManager::GetInstance().StopAllEvents();	
					isFirstEndScreenCall = false; 

					AudioManager::GetInstance().PlayLoadedEvent("event:/OST/Defeat");
					AudioManager::GetInstance().SetVolumeEvent("event:/OST/Defeat", AudioManager::GetInstance().PercentageToDb(AudioManager::GetInstance().GetCurrentVolume()));
				}

			}
			else {
				ShowUIObject("victoryscreenNewBestScore");

				if (isFirstEndScreenCall) { 
					AudioManager::GetInstance().StopAllEvents(); 
					isFirstEndScreenCall = false; 

					AudioManager::GetInstance().PlayLoadedEvent("event:/OST/NewRecord");
					AudioManager::GetInstance().SetVolumeEvent("event:/OST/NewRecord", AudioManager::GetInstance().PercentageToDb(AudioManager::GetInstance().GetCurrentVolume()));
				}
			}

			AudioManager::GetInstance().SetGameScreen(false);

			break;
		default:
			break;
		}

	}

	void UIManager::DetectClickOnButton(long x, long y) {
		for (const auto& pair : uiObjects) {
			if (pair.second->IsButton() && pair.second->IsPressed(static_cast<float>(x) / width, static_cast<float>(y) / height))
				pair.second->onClick();
		}
	}
	void UIManager::DetectHoverOnButton(long x, long y) {
		for (const auto& pair : uiObjects) {
			if (pair.second->IsPressed(static_cast<float>(x) / width, static_cast<float>(y) / height)) {
				if (!pair.second->IsHovered() && pair.second->IsButton()) {
					pair.second->HoverAnimation();
					if (isFirstHover) {
						isFirstHover = false;
						AudioManager::GetInstance().PlayLoadedEvent("event:/Menu/Hover");
					}
				}
			}
			else if (pair.second->IsHovered() && pair.second->IsButton()) {
				pair.second->RemoveHoverAnimation();
				isFirstHover = true;
			}
		}
	}

	void UIManager::UpdateMiniMap() {
		VehicleCamera& levelCam = CameraManager::GetInstance().GetLevelCamera();
		levelCam.Update();
		matViewProj = levelCam.GetMatViewProj();
		camPosition = levelCam.GetPosition();

		if (!isDisplayed) return;
		const int currentLevel = VehicleManager::GetInstance().GetVehicle()->GetLevel();
		for (auto& obstacle : obstaclesMiniMap) {
			Object3D* gameObject = obstacle.first.get();
			const std::pair<int, int> turnInfos = obstacle.second;

			if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
				gameObject->Draw();
			}
		}
	}

	void UIManager::Render(){
		if (!isDisplayed) return;
		if (WindowsEngine::GetInstance().GetGameState() == GameState::Pause || WindowsEngine::GetInstance().GetGameState() == GameState::Game)
			bar->Draw();
		mesh->Draw();

	}

	void UIManager::UpdateTimeHalfTurn() {
		const auto time = Chronometer::GetInstance().Elapsed();
		timeHalfTurnText->Write(std::format(L"{:.3f} sec", time - timeHalfTurn));
		timeHalfTurn = time;
	}
} // namespace RocketRace
