#include "stdafx.h"
#include "UI/UIManager.h"

#include "Audio/AudioManager.h"
#include "Camera/CameraManager.h"
#include "Camera/CameraType.h"
#include "Core/WindowsEngine.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Gameplay/GameState.h"
#include "Gameplay/ScoreManager.h"
#include "Input/InputManager.h"
#include "Light/LightManager.h"
#include "MeshObject/MiniMapMesh.h"
#include "Render/MeshManager.h"
#include "Space/SpaceManager.h"
#include "UI/TextRenderer.h"
#include "UI/UIImage.h"
#include "UI/UIText.h"
#include "Utils/Chronometer.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"

#include <gdiplus.h>

#include <chrono>
#include <climits>
#include <cstdlib>
#include <format>
#include <functional>
#include <memory>
#include <string>

using namespace DirectX;

namespace RocketRace
{
	namespace
	{
		// Actions des boutons du menu et des raccourcis clavier (HandleInputs)
		void PauseAction() noexcept
		{
			switch (WindowsEngine::GetInstance().GetGameState()) {
				case GameState::Game:
					WindowsEngine::GetInstance().SetGameState(GameState::Pause);
					Chronometer::GetInstance().Pause();
					break;

				case GameState::Pause:
					WindowsEngine::GetInstance().SetGameState(GameState::Game);
					Chronometer::GetInstance().Resume();
					break;

				default:
					break;
			}
		}

		void RestartAction()
		{
			BonusMalusManager::GetInstance().Reset();
			BonusMalusManager::GetInstance().Update();

			SpaceManager::GetInstance().RestartGame();
			WindowsEngine::GetInstance().SetGameState(GameState::Countdown);

			CameraManager::GetInstance().ResetToThirdPersonCamera();

			LightManager::GetInstance().Restart();

			AudioManager::GetInstance().OnPlay(true);
			AudioManager::GetInstance().PlayLoadedEvent("event:/Event/321");
			AudioManager::GetInstance().PlayLoadedEvent("event:/Event/DecaleGo");

			UIManager::GetInstance().ResetCountdown();
			UIManager::GetInstance().ResetTimeHalfTurn();
		}

		void QuitAction() noexcept
		{
			WindowsEngine::GetInstance().Quit();
		}

		void FullScreenAction()
		{
			WindowsEngine::GetInstance().ChangeFullScreen();
		}

		void PlayAction()
		{
			WindowsEngine::GetInstance().SetGameState(GameState::Countdown);
			AudioManager::GetInstance().PlayLoadedEvent("event:/Event/321");
		}

		void VolumeUpAction()
		{
			AudioManager::GetInstance().PlayLoadedEvent("event:/Menu/Volume");
			AudioManager::GetInstance().RaiseVolume();
		}

		void VolumeDownAction()
		{
			AudioManager::GetInstance().PlayLoadedEvent("event:/Menu/Volume");
			AudioManager::GetInstance().DecreaseVolume();
		}
	}

	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void UIManager::Init() {
		// TextRenderer::Init() démarre GDI+, nécessaire aux polices ci-dessous
		spriteRenderer = std::make_unique<SpriteRenderer>();
		TextRenderer::Init();

		// ===== Polices =====
		int found;
		fontCollection = std::make_unique<Gdiplus::PrivateFontCollection>();	// Après TextRenderer::Init() : GDI+ doit être démarré
		fontCollection->AddFontFile(DataPath(L"Fonts/BAUHS93.ttf").c_str());
		Gdiplus::FontFamily fontFamily;
		fontCollection->GetFamilies(1, &fontFamily, &found);

		if (found > 0) {
			auto font1 = std::make_unique<Gdiplus::Font>(&fontFamily, 26.0f, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont(FontId::Regular, std::move(font1));

			auto font2 = std::make_unique<Gdiplus::Font>(&fontFamily, 40.0f, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont(FontId::Big, std::move(font2));

			auto font3 = std::make_unique<Gdiplus::Font>(&fontFamily, 60.0f, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont(FontId::VeryBig, std::move(font3));

			auto font4 = std::make_unique<Gdiplus::Font>(&fontFamily, 100.0f, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont(FontId::Gigantic, std::move(font4));
		}

		// ===== Taille de la fenêtre =====
		originalWidth = WindowsEngine::GetInstance().GetDevice()->GetWidth();
		originalHeight = WindowsEngine::GetInstance().GetDevice()->GetHeight();
		UpdateSize(originalWidth, originalHeight);

		// ===== Barre de tempête =====
		barRenderer = std::make_unique<SpriteRenderer>("Bar");
		AddUIBar(BarId::Storm, XMINT2(width / 2 - 150, 30), XMINT2(300, 20), DataPath("Textures/bar.dds"));
		AddUIImage(ObjectId::Skull, XMINT2(width / 2 - 150, 30), XMINT2(20, 20), DataPath("Textures/skull.dds"));
		AddUIImage(ObjectId::Car, XMINT2(width / 2 + 150, 30), XMINT2(40, 20), DataPath("Textures/car.dds"));

		// ===== Bonus/malus =====
		AddUIBar(BarId::Resize, XMINT2(width - 220, 95), XMINT2(200, 20), DataPath("Textures/barSmall.dds"));
		AddUIImage(ObjectId::Resize, XMINT2(width - 260, 100), XMINT2(30, 30), DataPath("Textures/resize.dds"));

		AddUIBar(BarId::Pixelation, XMINT2(width - 220, 135), XMINT2(200, 20), DataPath("Textures/barSmall.dds"));
		AddUIImage(ObjectId::Pixelation, XMINT2(width - 260, 140), XMINT2(30, 30), DataPath("Textures/pixelize.dds"));

		AddUIBar(BarId::RainbowOutline, XMINT2(width - 220, 175), XMINT2(200, 20), DataPath("Textures/barSmall.dds"));
		AddUIImage(ObjectId::RainbowOutline, XMINT2(width - 260, 180), XMINT2(30, 30), DataPath("Textures/colorDark.dds"));

		AddUIBar(BarId::Night, XMINT2(width - 220, 215), XMINT2(200, 20), DataPath("Textures/barSmall.dds"));
		AddUIImage(ObjectId::Night, XMINT2(width - 260, 220), XMINT2(30, 30), DataPath("Textures/Night.dds"));

		// ===== Flèche sur la minimap =====
		AddUIImage(ObjectId::MiniMapArrow, XMINT2(height * 2 / 11 - 8, height * 2 / 11 + 8), XMINT2(16, 16), DataPath("Textures/upArrow.dds"));

		// ===== Compte à rebours =====
		AddUIText(ObjectId::Countdown, XMINT2(width / 2 - 75, height / 2 + 75), XMINT2(150, 150),
			XMINT4(255, 255, 0, 0), XMINT4(0, 255, 255, 255), FontId::Gigantic, AlignmentLine::Center, AlignmentCol::Center);

		// ===== Informations en jeu =====
		AddUIText(ObjectId::Chrono, XMINT2(0, height-50), XMINT2(400, 50),
			XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), FontId::Regular, AlignmentLine::Bottom, AlignmentCol::Left);
		AddUIText(ObjectId::Speed, XMINT2(0, height), XMINT2(400, 50),
			XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), FontId::Regular, AlignmentLine::Bottom, AlignmentCol::Left);

		// ===== Compteur de vitesse - Dysfonctionnel =====
		AddUIImage(ObjectId::SpeedPanel, XMINT2(width - 200, height), XMINT2(200, 200), DataPath("Textures/speed.dds"));
		AddUIImage(ObjectId::SpeedArrow, XMINT2(width - 200, height), XMINT2(200, 200), DataPath("Textures/speedArrow.dds"));

		// ===== Pause =====
		// Bouton pause
		AddUIText(ObjectId::PauseButton, XMINT2(width - 40, 40), XMINT2(40, 40),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), FontId::Regular, AlignmentLine::Center, AlignmentCol::Center, PauseAction);
		UpdateUIText(ObjectId::PauseButton, std::wstring(L"||"));

		// Fond semi transparent
		AddUIText(ObjectId::PauseBackground, XMINT2(0, height), XMINT2(width, height),
			XMINT4(0, 255, 255, 255), XMINT4(64, 0, 0, 0), FontId::Regular, AlignmentLine::Center, AlignmentCol::Center);

		// Menu pause
		AddUIText(ObjectId::PauseTitle, XMINT2(width / 2 - 75, height / 2-100), XMINT2(150, 50),
			XMINT4(255, 0, 0, 0), XMINT4(80, 255, 255, 255), FontId::Big, AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText(ObjectId::PauseTitle, std::wstring(L"Pause"));

		AddUIText(ObjectId::ResumeButton, XMINT2(width / 2 - 175, height / 2 + 50), XMINT2(150, 100),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), FontId::Regular, AlignmentLine::Center, AlignmentCol::Center, PauseAction);
		UpdateUIText(ObjectId::ResumeButton, std::wstring(L"Resume"));

		AddUIText(ObjectId::RestartButton, XMINT2(width / 2 + 25, height / 2 + 50), XMINT2(150, 100),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), FontId::Regular, AlignmentLine::Center, AlignmentCol::Center, RestartAction);
		UpdateUIText(ObjectId::RestartButton, std::wstring(L"Restart"));

		AddUIText(ObjectId::QuitButton, XMINT2(width / 2 - 175, height / 2 + 170), XMINT2(150, 100),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), FontId::Regular, AlignmentLine::Center, AlignmentCol::Center, QuitAction);
		UpdateUIText(ObjectId::QuitButton, std::wstring(L"Quit Game"));

		AddUIText(ObjectId::FullScreenButton, XMINT2(width / 2 + 25, height / 2 + 170), XMINT2(150, 100),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), FontId::Regular, AlignmentLine::Center, AlignmentCol::Center, FullScreenAction);
		UpdateUIText(ObjectId::FullScreenButton, std::wstring(L"Full Screen"));

		// ===== Réglages son =====
		AddUIImage(ObjectId::SoundBackground, XMINT2(width-70, height / 2 + 160), XMINT2(50, 200), DataPath("Textures/soundBG.dds"));

		AddUIText(ObjectId::SoundPlus, XMINT2(width - 70, height / 2 +35), XMINT2(50, 50),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 255, 255), FontId::Big, AlignmentLine::Center, AlignmentCol::Center, VolumeUpAction);
		UpdateUIText(ObjectId::SoundPlus, std::wstring(L"+"));

		AddUIText(ObjectId::SoundPlusDisabled, XMINT2(width - 70, height / 2 + 35), XMINT2(50, 50),
			XMINT4(255, 128, 128, 128), XMINT4(255, 255, 255, 255), FontId::Big, AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText(ObjectId::SoundPlusDisabled, std::wstring(L"+"));

		AddUIImage(ObjectId::SoundIcon, XMINT2(width - 65, height/2+80), XMINT2(40, 40), DataPath("Textures/sound.dds"));

		AddUIText(ObjectId::SoundMinus, XMINT2(width - 70, height / 2 + 135), XMINT2(50, 50),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 255, 255), FontId::VeryBig, AlignmentLine::Center, AlignmentCol::Center, VolumeDownAction);
		UpdateUIText(ObjectId::SoundMinus, std::wstring(L"-"));

		AddUIText(ObjectId::SoundMinusDisabled, XMINT2(width - 70, height / 2 + 135), XMINT2(50, 50),
			XMINT4(255, 128, 128, 128), XMINT4(255, 255, 255, 255), FontId::VeryBig, AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText(ObjectId::SoundMinusDisabled, std::wstring(L"-"));

		// ===== Écran titre =====
		AddUIImage(ObjectId::TitleScreen, XMINT2(0, height), XMINT2(width, height), DataPath("Textures/NewTitleScreen.dds"));

		AddUIText(ObjectId::PlayButton, XMINT2(300, height - 125), XMINT2(150, 100),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0), FontId::VeryBig, AlignmentLine::Center, AlignmentCol::Center, PlayAction);
		UpdateUIText(ObjectId::PlayButton, std::wstring(L"PLAY"));

		// ===== Écran de fin =====
		AddUIImage(ObjectId::EndScreen, XMINT2(0, height), XMINT2(width, height), DataPath("Textures/NewLostscreen.dds"));

		AddUIText(ObjectId::EndScreenTitle, XMINT2(width - 550, height / 2-100), XMINT2(400, 100),
			XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), FontId::VeryBig, AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText(ObjectId::EndScreenTitle, std::wstring(L"Game Over"));

		AddUIText(ObjectId::PlayAgainButton, XMINT2(width - 450, height / 2 + 75), XMINT2(200, 150),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0), FontId::Big, AlignmentLine::Center, AlignmentCol::Center, RestartAction);
		UpdateUIText(ObjectId::PlayAgainButton, std::wstring(L"PLAY\nAGAIN"));

		AddUIText(ObjectId::EndScreenTime, XMINT2(width - 700, height - 150), XMINT2(700, 100),
			XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), FontId::Big, AlignmentLine::Center, AlignmentCol::Center);

		AddUIText(ObjectId::BestScore, XMINT2(width - 700, height-100), XMINT2(700, 100),
			XMINT4(255, 128, 128, 128), XMINT4(0, 0, 0, 0), FontId::Big, AlignmentLine::Center, AlignmentCol::Center);

		AddUIText(ObjectId::NewBestScore, XMINT2(width - 700, height - 100), XMINT2(700, 100),
			XMINT4(255, 20, 255, 20), XMINT4(0, 0, 0, 0), FontId::Big, AlignmentLine::Center, AlignmentCol::Center);
		UpdateUIText(ObjectId::NewBestScore, std::wstring(L"New Best Score !"));

		UpdateUI();

		// ===== Texture du temps au demi-tour =====
		timeHalfTurnText = std::make_unique<TextRenderer>(WindowsEngine::GetInstance().GetDevice(), 800, 400,
			fonts.at(FontId::Gigantic).get(), XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0));
		timeHalfTurn = 0.0f;
		timeHalfTurnText->Align(AlignmentLine::Center, AlignmentCol::Center);

		// ===== Minimap =====
		// Modèle, tours où l'objet est présent (premier, dernier) et rayon
		struct MiniMapObject { const char* file; const char* dir; int firstTurn; int lastTurn; float radius; };
		static constexpr MiniMapObject MINI_MAP_OBJECTS[] = {
			{ "ChaineMontagnes1-1-1.obj",	"Models/Global/ChaineMontagnes/",		0, INT_MAX,				RADIUS_PLANET },
			{ "ChaineMontagnes1-1-2.obj",	"Models/Global/ChaineMontagnes/",		0, INT_MAX,				RADIUS_PLANET },
			{ "ChaineMontagnes1-2-1.obj",	"Models/Global/ChaineMontagnes/",		0, INT_MAX,				RADIUS_PLANET },
			{ "ChaineMontagnes1-2-2.obj",	"Models/Global/ChaineMontagnes/",		0, INT_MAX,				RADIUS_PLANET },
			{ "ChaineMontagnes2-1-1.obj",	"Models/Global/ChaineMontagnes/",		0, INT_MAX,				RADIUS_PLANET },
			{ "ChaineMontagnes2-1-2.obj",	"Models/Global/ChaineMontagnes/",		0, INT_MAX,				RADIUS_PLANET },
			{ "ChaineMontagnes2-2-1.obj",	"Models/Global/ChaineMontagnes/",		0, INT_MAX,				RADIUS_PLANET },
			{ "ChaineMontagnes2-2-2.obj",	"Models/Global/ChaineMontagnes/",		0, INT_MAX,				RADIUS_PLANET },
			{ "Planete.obj",				"Models/Global/",						0, INT_MAX,				RADIUS_PLANET - 0.2f },
			{ "BiomeFroid_BigRock.obj",		"Models/BiomeFroid/Roches/",			1, END_TURN_ROCK,		RADIUS_PLANET },
			{ "BiomeFroid_Avalanche.obj",	"Models/BiomeFroid/Roches/",			1, END_TURN_AVALANCHE,	RADIUS_PLANET },
			{ "BiomeChaud_Lave.obj",		"Models/BiomeChaud/DeathZones/Lave/",	3, INT_MAX,				RADIUS_PLANET },
		};

		// La minimap redessine la planète en réduction, centrée sur l'origine, vue par la caméra de niveau
		// (placée à RADIUS_PLANET + Y_DIFF_LEVEL du centre) : réduite 6,5 fois, la planète entière tient dans le cadre.
		// Les modèles ont un rayon de 1, d'où l'échelle rayon / réduction.
		constexpr float MINI_MAP_REDUCTION = 6.5f;
		for (const auto& [file, dir, firstTurn, lastTurn, radius] : MINI_MAP_OBJECTS) {
			auto object = std::make_unique<MiniMapMesh>(MeshManager::GetInstance().Get(file, DataPath(dir)));
			const float scale = radius / MINI_MAP_REDUCTION;
			object->UpdateMatScaling(XMMatrixScaling(scale, scale, scale));
			obstaclesMiniMap.emplace_back(std::move(object), std::pair{ firstTurn, lastTurn });
		}
	}

	void UIManager::HandleInputs() {
		if (!isDisplayed) return;

		UIManager::GetInstance().DetectHoverOnButton(InputManager::GetInstance().mouseX, InputManager::GetInstance().mouseY);

		if (InputManager::GetInstance().IsKeyReleased(DIK_ESCAPE)) {
			PauseAction();
		}
		if (InputManager::GetInstance().IsKeyReleased(DIK_BACK) && WindowsEngine::GetInstance().GetGameState() == GameState::Pause) {
			RestartAction();
		}
		if (InputManager::GetInstance().IsLeftButtonReleased()) {
			UIManager::GetInstance().DetectClickOnButton(InputManager::GetInstance().mouseX, InputManager::GetInstance().mouseY);
		}
	}

	void UIManager::UpdateUI() {
		// Coordonnées du crâne sur la barre
		const float skullX = width / 2.0f + (SpaceManager::GetInstance().GetPercent() * 300.0f - 160.0f) * ScaleX();
		const float skullY = 30 * ScaleY();
		MoveUIObject(ObjectId::Skull, skullX, skullY);

		// Rotation de l'aiguille du compteur de vitesse
		const float angle = -VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed()/50* 3*XM_PI/2 - 5*XM_PI/4;
		RotateUIObject(ObjectId::SpeedArrow, angle);

		// Tout est caché, puis chaque état ci-dessous réaffiche ses éléments
		for (auto& pair : uiObjects) {
			HideUIObject(pair.first);
		}
		for (auto& pair : uiBars) {
			HideUIBar(pair.first);
		}

		// Coordonnées de la flèche sur la minimap
		const int windowHeight = WindowsEngine::GetInstance().GetDevice()->GetHeight();
		MoveUIObject(ObjectId::MiniMapArrow, windowHeight / 5.5f - 8 * ScaleX(), windowHeight / 5.5f + 8 * ScaleY());

		// Couleur des textes selon la caméra
		if (CameraManager::GetInstance().GetCurrentCameraType() == CameraType::FirstPerson) {
			UpdateUITextColor(ObjectId::Speed, XMINT4(255, 0, 0, 0));
			UpdateUITextColor(ObjectId::Chrono, XMINT4(255, 0, 0, 0));
		}
		else {
			UpdateUITextColor(ObjectId::Speed, XMINT4(255, 255, 255, 255));
			UpdateUITextColor(ObjectId::Chrono, XMINT4(255, 255, 0, 0));
		}

		switch (WindowsEngine::GetInstance().GetGameState())
		{
		case GameState::TitleScreen:	// Écran titre
			ShowUIObject(ObjectId::TitleScreen);
			ShowUIObject(ObjectId::PlayButton);

			AudioManager::GetInstance().SetGameScreen(false);
			countdown = std::chrono::duration<float>(3);
			startTime = std::chrono::steady_clock::time_point();
			break;

		case GameState::Countdown:
			if (startTime == std::chrono::steady_clock::time_point()) {
				startTime = std::chrono::steady_clock::now();
				SpaceManager::GetInstance().Update();				// On met à jour la scène
			}
			countdown = startTime - std::chrono::steady_clock::now() + std::chrono::duration<float>(3.5);

			if (countdown.count() >= 1.0) {
				isFirstEndScreenCall = true;

				ShowUIObject(ObjectId::MiniMapArrow);
				UpdateUIText(ObjectId::Countdown, std::format(L"{:.0f}", countdown.count()));
				ShowUIObject(ObjectId::Countdown);
				break;
			}
			else {
				WindowsEngine::GetInstance().SetGameState(GameState::Game);
				Chronometer::GetInstance().Start();
				AudioManager::GetInstance().OnPlay(false);
				CameraManager::GetInstance().GetCurrentVehicleCamera()->SetCamSpeed(0.15f);
			}
			[[fallthrough]];	// Fin du compte à rebours : on affiche l'UI de jeu dès cette image

		case GameState::Game:	// UI en jeu
			isFirstEndScreenCall = true;

			ShowUIObject(ObjectId::MiniMapArrow);

			UpdateUIBar(BarId::Storm, SpaceManager::GetInstance().GetPercent());
			ShowUIBar(BarId::Storm);
			ShowUIObject(ObjectId::Skull);
			ShowUIObject(ObjectId::Car);

			UpdateBonusMalusUI();

			ShowUIObject(ObjectId::PauseButton);

			ShowUIObject(ObjectId::Speed);
			ShowUIObject(ObjectId::Chrono);
			UpdateUIText(ObjectId::Speed, std::to_wstring(static_cast<int>(std::abs(VehicleManager::GetInstance().GetVehicle()->GetCurrentSpeed() * 2))) + L" km/h");
			UpdateUIText(ObjectId::Chrono, std::format(L"Elapsed Time : {:.3f} sec", Chronometer::GetInstance().Elapsed()));

			AudioManager::GetInstance().SetGameScreen(true);
			break;

		case GameState::Pause:	// UI de pause par-dessus l'UI en jeu
			isFirstEndScreenCall = true;

			ShowUIObject(ObjectId::MiniMapArrow);

			UpdateUIBar(BarId::Storm, SpaceManager::GetInstance().GetPercent());
			ShowUIBar(BarId::Storm);
			ShowUIObject(ObjectId::Skull);
			ShowUIObject(ObjectId::Car);

			UpdateBonusMalusUI();

			ShowUIObject(ObjectId::PauseButton);

			ShowUIObject(ObjectId::Speed);
			ShowUIObject(ObjectId::Chrono);

			// Menu pause
			ShowUIObject(ObjectId::PauseTitle);
			ShowUIObject(ObjectId::ResumeButton);
			ShowUIObject(ObjectId::RestartButton);
			ShowUIObject(ObjectId::QuitButton);
			ShowUIObject(ObjectId::PauseBackground);
			ShowUIObject(ObjectId::FullScreenButton);
			if (WindowsEngine::GetInstance().IsFullScreen()) {
				UpdateUIText(ObjectId::FullScreenButton, std::wstring(L"Windowed mode"));
			}
			else {
				UpdateUIText(ObjectId::FullScreenButton, std::wstring(L"Full Screen mode"));
			}

			// Volume
			ShowUIObject(ObjectId::SoundBackground);
			if (AudioManager::GetInstance().GetCurrentVolume() >= 6) { ShowUIObject(ObjectId::SoundPlusDisabled); }
			else { ShowUIObject(ObjectId::SoundPlus); }
			if (AudioManager::GetInstance().GetCurrentVolume() <= 0) { ShowUIObject(ObjectId::SoundMinusDisabled); }
			else { ShowUIObject(ObjectId::SoundMinus); }
			ShowUIObject(ObjectId::SoundIcon);

			AudioManager::GetInstance().SetVolumeEvent("event:/DistanceSounds/Storm", -80.0f);
			AudioManager::GetInstance().SetVolumeEvent("event:/DistanceSounds/Heart", -80.0f);
			AudioManager::GetInstance().SetVolumeEvent("event:/DistanceSounds/Thunder", -80.0f);
			AudioManager::GetInstance().SetGameScreen(false);
			break;

		case GameState::EndScreen:	// Écran de fin
			ShowUIObject(ObjectId::EndScreen);
			ShowUIObject(ObjectId::EndScreenTitle);
			ShowUIObject(ObjectId::PlayAgainButton);
			ShowUIObject(ObjectId::EndScreenTime);
			UpdateUIText(ObjectId::EndScreenTime, std::format(L"Time : {:.3f} sec", Chronometer::GetInstance().Elapsed()));

			if (Chronometer::GetInstance().Elapsed() < ScoreManager::GetInstance().GetBest()) {
				ShowUIObject(ObjectId::BestScore);
				UpdateUIText(ObjectId::BestScore, std::format(L"Personal Best : {:.3f} sec", ScoreManager::GetInstance().GetBest()));

				if (isFirstEndScreenCall) {
					AudioManager::GetInstance().StopAllEvents();
					isFirstEndScreenCall = false;

					AudioManager::GetInstance().PlayLoadedEvent("event:/OST/Defeat");
					AudioManager::GetInstance().SetVolumeEvent("event:/OST/Defeat", AudioManager::GetInstance().PercentageToDb(AudioManager::GetInstance().GetCurrentVolume()));
				}
			}
			else {
				ShowUIObject(ObjectId::NewBestScore);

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

	void UIManager::UpdateMiniMap() {
		VehicleCamera& levelCam = CameraManager::GetInstance().GetLevelCamera();
		levelCam.Update();
		matViewProj = levelCam.GetMatViewProj();
		camPosition = levelCam.GetPosition();

		if (!isDisplayed) return;

		const int currentLevel = VehicleManager::GetInstance().GetVehicle()->GetLevel();
		for (auto& obstacle : obstaclesMiniMap) {
			Drawable* drawable = obstacle.first.get();
			const std::pair<int, int> turnInfos = obstacle.second;

			if (turnInfos.first <= currentLevel && turnInfos.second >= currentLevel) {
				drawable->Draw();
			}
		}
	}

	void UIManager::Render() {
		if (!isDisplayed) return;

		if (WindowsEngine::GetInstance().GetGameState() == GameState::Pause || WindowsEngine::GetInstance().GetGameState() == GameState::Game) {
			barRenderer->Draw();
		}
		spriteRenderer->Draw();
	}

	// ==================================================================================================================================================== //
	// ============================================================= CRÉATION DES ÉLÉMENTS ================================================================ //
	// ==================================================================================================================================================== //

	void UIManager::AddUIText(ObjectId id, XMINT2 position, XMINT2 size, XMINT4 newBrushColor, XMINT4 newBackgroundColor, FontId fontId, AlignmentLine alignmentLine, AlignmentCol alignmentCol, const std::function<void()>& action) {
		auto text = std::make_unique<TextRenderer>(WindowsEngine::GetInstance().GetDevice(), size.x, size.y, fonts.at(fontId).get(), newBrushColor, newBackgroundColor);
		text->Align(alignmentLine, alignmentCol);

		const size_t key = spriteRenderer->AddSpriteText(text->GetTextureView(), position.x, position.y);
		const XMFLOAT2 textPos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 textSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiObjects.try_emplace(id, std::make_unique<UIText>(std::move(text), textPos, textSize, newBrushColor, newBackgroundColor, key, action));
	}

	void UIManager::AddUIImage(ObjectId id, XMINT2 position, XMINT2 size, std::string texture, const std::function<void()>& action) {
		const size_t key = spriteRenderer->AddSprite(texture, position.x, position.y, size.x, size.y);
		const XMFLOAT2 imagePos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 imageSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiObjects.try_emplace(id, std::make_unique<UIImage>(imagePos, imageSize, key, action));
	}

	void UIManager::AddUIBar(BarId id, XMINT2 position, XMINT2 size, std::string texture, const std::function<void()>& action) {
		const size_t key = barRenderer->AddSprite(texture, position.x, position.y, size.x, size.y);
		const XMFLOAT2 barPos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 barSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiBars.try_emplace(id, std::make_unique<UIImage>(barPos, barSize, key, action));
	}

	// ==================================================================================================================================================== //
	// ===================================================================== BOUTONS ====================================================================== //
	// ==================================================================================================================================================== //

	void UIManager::DetectClickOnButton(long x, long y) {
		for (const auto& pair : uiObjects) {
			if (pair.second->IsButton() && pair.second->IsPressed(static_cast<float>(x) / width, static_cast<float>(y) / height)) {
				pair.second->onClick();
			}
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

	// ==================================================================================================================================================== //
	// ===================================================== BONUS/MALUS ET TEMPS AU DEMI-TOUR ============================================================ //
	// ==================================================================================================================================================== //

	void UIManager::UpdateBonusMalusUI() {
		const BonusMalusManager& bonusMalus = BonusMalusManager::GetInstance();
		struct BonusMalusUI { int remainingTime; ObjectId icon; BarId bar; int duration; };
		const BonusMalusUI effects[] = {
			{ bonusMalus.GetResizeTime(),			ObjectId::Resize,			BarId::Resize,			RESIZE_DURATION },
			{ bonusMalus.GetPixelationTime(),		ObjectId::Pixelation,		BarId::Pixelation,		BONUS_MALUS_DURATION },
			{ bonusMalus.GetRainbowOutlineTime(),	ObjectId::RainbowOutline,	BarId::RainbowOutline,	BONUS_MALUS_DURATION },
			{ bonusMalus.GetNightTime(),			ObjectId::Night,			BarId::Night,			BONUS_MALUS_DURATION },
		};

		// Effets actifs empilés du plus petit au plus grand temps restant
		std::multimap<int, const BonusMalusUI*> active;
		for (const BonusMalusUI& effect : effects) {
			if (effect.remainingTime > 0) active.emplace(effect.remainingTime, &effect);
		}

		int row = 0;
		for (const auto& [remainingTime, effect] : active) {
			MoveUIObject(effect->icon, width - 50 * ScaleX(), (100 + row * 40) * ScaleY());
			MoveUIBar(effect->bar, width - 260 * ScaleX(), (95 + row * 40) * ScaleY());
			UpdateUIBar(effect->bar, static_cast<float>(remainingTime) / effect->duration);
			ShowUIBar(effect->bar);
			ShowUIObject(effect->icon);
			++row;
		}
	}

	void UIManager::UpdateTimeHalfTurn() {
		const auto time = Chronometer::GetInstance().Elapsed();
		timeHalfTurnText->Write(std::format(L"{:.3f} sec", time - timeHalfTurn));
		timeHalfTurn = time;
	}
} // namespace RocketRace
