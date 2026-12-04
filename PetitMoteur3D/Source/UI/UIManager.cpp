#include "stdafx.h"
#include "UI/UIManager.h"

#include "Audio/AudioManager.h"
#include "Camera/CameraType.h"
#include "Core/Moteur.h"
#include "Core/MoteurWindows.h"
#include "GameObject/DirectXMeshObject.h"
#include "Gameplay/BonusMalusManager.h"
#include "MeshObject/MiniMapMesh.h"
#include "Ressource/ChargeurOBJ.h"
#include "UI/AfficheurTexte.h"
#include "UI/functions.h"
#include "UI/UIImage.h"
#include "UI/UITexte.h"
#include "Utils/Chronometer.h"
#include "Utils/Constantes.h"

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

namespace PM3D
{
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
	    const size_t key = mesh->AjouterSpriteTexte(pTexte->GetTextureView(), position.x, position.y);
		const XMFLOAT2 textPos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 textSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiObjects.try_emplace(id, std::make_unique<UITexte>(std::move(pTexte), textPos, textSize, _brushColor, _backgroundColor, key, _f));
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
		const size_t key = mesh->AjouterSpriteTexte(pTexte->GetTextureView(), position.x, position.y);
		const XMFLOAT2 textPos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 textSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiObjects.try_emplace(id, std::make_unique<UITexte>(std::move(pTexte), textPos, textSize, _brushColor, _backgroundColor, key));
	}

	void UIManager::AddUIImage(std::string id, XMINT2 position, XMINT2 size, std::string texture, std::function<void()>& _f) {
		const size_t key = mesh->AjouterSprite(texture, position.x, position.y, size.x, size.y);
		const XMFLOAT2 imagePos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 imageSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiObjects.try_emplace(id, std::make_unique<UIImage>(imagePos, imageSize, key, _f));
	}
	void UIManager::AddUIBar(std::string id, XMINT2 position, XMINT2 size, std::string texture, std::function<void()>& _f) {
		const size_t key = bar->AjouterSprite(texture, position.x, position.y, size.x, size.y);
		const XMFLOAT2 bartPos{static_cast<float>(position.x) / width, static_cast<float>(position.y) / height};
		const XMFLOAT2 barSize{static_cast<float>(size.x) / width, static_cast<float>(size.y) / height};

		uiBars.try_emplace(id, std::make_unique<UIImage>(bartPos, barSize, key, _f));
	}

	void UIManager::Init() {
		//======================================================================= UI ==========================================================================
		// Création d’un objet sprite
		// Création de l’afficheur de sprites et ajout des sprites
		// Initialisation de l'afficheur de texte
		std::unique_ptr<AfficheurSprite> pAfficheurSprite = std::make_unique<AfficheurSprite>();
		AfficheurTexte::Init();
		SetMesh(std::move(pAfficheurSprite));

		// Récupération de la police
		Gdiplus::FontFamily* pFontFamily;
		int found;
		Gdiplus::PrivateFontCollection privateFontCollection;
		privateFontCollection.AddFontFile(L".\\Fonts\\BAUHS93.ttf");
		pFontFamily = static_cast<Gdiplus::FontFamily*>(malloc(sizeof(Gdiplus::FontFamily)));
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
			auto pPolice4 = std::make_unique<Gdiplus::Font>(pFontFamily, 100.0f,
				Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
			AddFont("gigantic", std::move(pPolice4));
		}
		free(pFontFamily);

		// Initialisation de la taille de la fenêtre
		originalWidth = MoteurWindows::GetInstance().GetDispositif()->GetLargeur();
		originalHeight = MoteurWindows::GetInstance().GetDispositif()->GetHauteur();
		UpdateSize(originalWidth, originalHeight);

		// Creation de la barre
		std::unique_ptr<AfficheurSprite> pAfficheurSprite2 = std::make_unique<AfficheurSprite>("Bar");
		bar = std::move(pAfficheurSprite2);
		AddUIBar("stormBar", XMINT2(width / 2 - 150, 30), XMINT2(300, 20), "Textures/bar.dds", f_void); 
		AddUIImage("skull", XMINT2(width / 2 - 150, 30), XMINT2(20, 20), "Textures/skull.dds", f_void);
		AddUIImage("car", XMINT2(width / 2 + 150, 30), XMINT2(40, 20), "Textures/car.dds", f_void);

		//Affichage des Bonus/Malus
		AddUIBar("resizeBar", XMINT2(width - 220, 95), XMINT2(200, 20), "Textures/barSmall.dds", f_void);
		AddUIImage("resize", XMINT2(width - 260, 100), XMINT2(30, 30), "Textures/resize.dds", f_void);
		AddUIBar("pixelisationBar", XMINT2(width - 220, 135), XMINT2(200, 20), "Textures/barSmall.dds", f_void);
		AddUIImage("pixelisation", XMINT2(width - 260, 140), XMINT2(30, 30), "Textures/pixelize.dds", f_void);
		AddUIBar("colorEffectBar", XMINT2(width - 220, 175), XMINT2(200, 20), "Textures/barSmall.dds", f_void);
		AddUIImage("colorEffect", XMINT2(width - 260, 180), XMINT2(30, 30), "Textures/colorDark.dds", f_void);
		AddUIBar("nightBar", XMINT2(width - 220, 215), XMINT2(200, 20), "Textures/barSmall.dds", f_void);
		AddUIImage("night", XMINT2(width - 260, 220), XMINT2(30, 30), "Textures/Night.dds", f_void);

		// Flèche sur la minimap
		AddUIImage("miniMap", XMINT2(height * 2 / 11 - 8, height * 2 / 11 + 8), XMINT2(16, 16), "Textures/upArrow.dds", f_void);

		//Compte a rebourd
		AddUIText("countdown", XMINT2(width / 2 - 75, height / 2 + 75), XMINT2(150, 150),
			XMINT4(255, 255, 0, 0), XMINT4(0, 255, 255, 255), "gigantic", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);

		// Informations
		AddUIText("chrono", XMINT2(0, height-50), XMINT2(400, 50),
			XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::BOT, AlignmentCol::LEFT);
		AddUIText("speed", XMINT2(0, height), XMINT2(400, 50),
			XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), "regular", AlignmentLine::BOT, AlignmentCol::LEFT);

		// Compteur de vitesse - Dysfonctionnel
		AddUIImage("speedPanel", XMINT2(width - 200, height), XMINT2(200, 200), "Textures/speed.dds", f_void);
		AddUIImage("speedArrow", XMINT2(width - 200, height), XMINT2(200, 200), "Textures/speedArrow.dds", f_void);

		// **** PAUSE ****
		// Bouton pause
		AddUIText("pauseButton", XMINT2(width - 40, 40), XMINT2(40, 40),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_pause);
		UpdateUIText("pauseButton", std::wstring(L"||"));

		// Fond semi transparent
		AddUIText("backgroundPause", XMINT2(0, height), XMINT2(width, height),
			XMINT4(0, 255, 255, 255), XMINT4(64, 0, 0, 0), "regular", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);

		// Menu pause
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

		// Réglages son
		AddUIImage("soundBG", XMINT2(width-70, height / 2 + 160), XMINT2(50, 200), "Textures/soundBG.dds", f_void);
		AddUIText("soundPlus", XMINT2(width - 70, height / 2 +35), XMINT2(50, 50),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 255, 255), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_volumeUp);
		UpdateUIText("soundPlus", std::wstring(L"+"));
		AddUIText("soundPlusDisabled", XMINT2(width - 70, height / 2 + 35), XMINT2(50, 50),
			XMINT4(255, 128, 128, 128), XMINT4(255, 255, 255, 255), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
		UpdateUIText("soundPlusDisabled", std::wstring(L"+"));
		AddUIImage("sound", XMINT2(width - 65, height/2+80), XMINT2(40, 40), "Textures/sound.dds", f_void);
		AddUIText("soundMinus", XMINT2(width - 70, height / 2 + 135), XMINT2(50, 50),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 255, 255), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_volumeDown);
		UpdateUIText("soundMinus", std::wstring(L"-"));
		AddUIText("soundMinusDisabled", XMINT2(width - 70, height / 2 + 135), XMINT2(50, 50),
			XMINT4(255, 128, 128, 128), XMINT4(255, 255, 255, 255), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
		UpdateUIText("soundMinusDisabled", std::wstring(L"-"));

		//Ecran titre
		AddUIImage("titlescreen", XMINT2(0, height), XMINT2(width, height), "Textures/NewTitleScreen.dds", f_void);
		AddUIText("titlescreenButton", XMINT2(300, height - 125), XMINT2(150, 100),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_play);
		UpdateUIText("titlescreenButton", std::wstring(L"PLAY"));

		//Ecran de fin
		AddUIImage("victoryscreen", XMINT2(0, height), XMINT2(width, height), "Textures/NewLostscreen.dds", f_void);
		AddUIText("victoryscreenText", XMINT2(width - 550, height / 2-100), XMINT2(400, 100),
			XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), "verybig", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
		UpdateUIText("victoryscreenText", std::wstring(L"Game Over"));
		AddUIText("victoryscreenButton", XMINT2(width - 450, height / 2 + 75), XMINT2(200, 150),
			XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL, f_restart);
		UpdateUIText("victoryscreenButton", std::wstring(L"PLAY\nAGAIN"));
		AddUIText("victoryscreenTimer", XMINT2(width - 700, height - 150), XMINT2(700, 100),
			XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
		AddUIText("victoryscreenBestScore", XMINT2(width - 700, height-100), XMINT2(700, 100),
			XMINT4(255, 128, 128, 128), XMINT4(0, 0, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
		AddUIText("victoryscreenNewBestScore", XMINT2(width - 700, height - 100), XMINT2(700, 100),
			XMINT4(255, 20, 255, 20), XMINT4(0, 0, 0, 0), "big", AlignmentLine::CENTERLINE, AlignmentCol::CENTERCOL);
		UpdateUIText("victoryscreenNewBestScore", std::wstring(L"New Best Score !"));

		UpdateUI();

		//mise à jour de la texture du temps de demi tour
		timeHalfTurnText = std::make_unique<AfficheurTexte>(MoteurWindows::GetInstance().GetDispositif(), 800, 400,
			fonts["gigantic"].get(), XMINT4(255, 0, 0, 0), XMINT4(255, 255, 0, 0));
		timeHalfTurn = 0.0f;
		timeHalfTurnText->AlignCenterCol();
		timeHalfTurnText->AlignCenterLine();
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
		ChargeurOBJ chargeurLave;

		//Importation des montagnes, de la planète et des objets temporaires
		chargeurPlanet.Chargement(ParametresChargement{ "Planete.obj", ".\\Modeles\\Global\\" });
		chargeurMontagne111.Chargement(ParametresChargement{ "ChaineMontagnes1-1-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne112.Chargement(ParametresChargement{ "ChaineMontagnes1-1-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne121.Chargement(ParametresChargement{ "ChaineMontagnes1-2-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne122.Chargement(ParametresChargement{ "ChaineMontagnes1-2-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne211.Chargement(ParametresChargement{ "ChaineMontagnes2-1-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne212.Chargement(ParametresChargement{ "ChaineMontagnes2-1-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne221.Chargement(ParametresChargement{ "ChaineMontagnes2-2-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne222.Chargement(ParametresChargement{ "ChaineMontagnes2-2-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurRoche1.Chargement(ParametresChargement{ "BiomeFroid_BigRock.obj", ".\\Modeles\\BiomeFroid\\Roches\\" });
		chargeurRoche2.Chargement(ParametresChargement{ "BiomeFroid_Avalanche.obj", ".\\Modeles\\BiomeFroid\\Roches\\" });
		chargeurLave.Chargement(ParametresChargement{ "BiomeChaud_Lave.obj", ".\\Modeles\\BiomeChaud\\DeathZones\\Lave\\" });

		// Mise à jour de la scale des objets de la minimap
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
		std::unique_ptr<MiniMapMesh> pLave = std::make_unique<MiniMapMesh>(chargeurLave);
		pLave->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f, RADIUS_PLANET / 6.5f));

		// Ajout des tours ou l'objet est présent
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pMontagne111))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pMontagne112))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pMontagne121))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pMontagne122))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pMontagne211))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pMontagne212))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pMontagne221))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pMontagne222))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pPlanetDX))] = std::pair<int, int>(0, INT_MAX);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pRoche1))] = std::pair<int, int>(1, END_TURN_ROCHE);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pRoche2))] = std::pair<int, int>(1, END_TURN_AVALANCHE);
		obstaclesMiniMap[std::make_unique<DirectXMeshObject>(std::move(pLave))] = std::pair<int, int>(3, INT_MAX);
	}

	void UIManager::HandleInputs() {
		if (!isDisplayed) return;
		UIManager::GetInstance().DetectHoverOnButton(InputManager::GetInstance().mouseX, InputManager::GetInstance().mouseY);

		if (InputManager::GetInstance().ToucheRelachee(DIK_ESCAPE)) {
			f_pause();
		}
		if (InputManager::GetInstance().ToucheRelachee(DIK_BACK) && MoteurWindows::GetInstance().GetGameState()==PAUSE) {
			f_restart();
		}
		if (InputManager::GetInstance().is_leftbutton_released()) {
			UIManager::GetInstance().DetectClickOnButton(InputManager::GetInstance().mouseX, InputManager::GetInstance().mouseY);
		}	// Est-il temps de rendre l’image ?
	}

	void UIManager::UpdateBonusMalusUI() {
		std::multimap<int, std::string> map;
		if (BonusMalusManager::GetInstance().GetResizeTime() > 0) map.insert(std::pair{ BonusMalusManager::GetInstance().GetResizeTime(), "resize" });
		if (BonusMalusManager::GetInstance().GetPixelisationTime() > 0) map.insert(std::pair{ BonusMalusManager::GetInstance().GetPixelisationTime(), "pixelisation" });
		if (BonusMalusManager::GetInstance().GetColorEffectTime() > 0) map.insert(std::pair{ BonusMalusManager::GetInstance().GetColorEffectTime(), "colorEffect" });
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
		const int windowHeight = MoteurWindows::GetInstance().GetDispositif()->GetHauteur();
		MoveUIObject("miniMap", windowHeight / 5.5f - 8 * ScaleX(), windowHeight / 5.5f + 8 * ScaleY());

		if (CameraManager::GetInstance().GetCurrentCameraType() == FIRST_PERSON) {
			UpdateUITextColor("speed", XMINT4(255, 0, 0, 0));
			UpdateUITextColor("chrono", XMINT4(255, 0, 0, 0));
		}
		else {
			UpdateUITextColor("speed", XMINT4(255, 255, 255, 255));
			UpdateUITextColor("chrono", XMINT4(255, 255, 0, 0));
		}

		switch (MoteurWindows::GetInstance().GetGameState())
		{
		case TITLESCREEN: //Affichage de l'écran titre
			ShowUIObject("titlescreen");
			ShowUIObject("titlescreenButton");

			AudioManager::GetInstance().SetIsGameScreen(false);
			countdown = std::chrono::duration<float>(3);
			startTime = std::chrono::high_resolution_clock::time_point();
			break;
		case COUNTDOWN:
			if (startTime == std::chrono::high_resolution_clock::time_point()) {
				startTime = std::chrono::high_resolution_clock::now();
				SpaceManager::GetInstance().Update();				// On met à jour la scène
			}
			countdown = startTime - std::chrono::high_resolution_clock::now() + std::chrono::duration<float>(3.5);
			if (countdown.count() >= 1.0) {
				firstCallEndscreen = true;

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
				MoteurWindows::GetInstance().SetGameState(GAME);
				Chronometer::GetInstance().Start();
				AudioManager::GetInstance().OnPlay(false);
				CameraManager::GetInstance().GetCurrentVehiculeCamera()->SetCamSpeed(0.15f);
			}
			[[fallthrough]];	// Fin du compte à rebours : on affiche l'UI de jeu dès cette image
		case GAME: //Affichage de l'UI en jeu

			firstCallEndscreen = true;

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
			//UpdateMiniMap();

			AudioManager::GetInstance().SetIsGameScreen(true);

			break;
		case PAUSE: //Affichage de l'UI de pause et de l'UI en jeu

			firstCallEndscreen = true;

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
			if (MoteurWindows::GetInstance().GetFullScreenState()) {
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
			AudioManager::GetInstance().SetIsGameScreen(false);

			break;
		case ENDSCREEN: //Affichage de l'écran de fin

			ShowUIObject("victoryscreen");
			ShowUIObject("victoryscreenText");
			ShowUIObject("victoryscreenButton");
			ShowUIObject("victoryscreenTimer");
			UpdateUIText("victoryscreenTimer", std::format(L"Time : {:.3f} sec", Chronometer::GetInstance().Elapsed()));

			if (Chronometer::GetInstance().Elapsed() < MoteurWindows::GetInstance().GetBestScore()) {
				ShowUIObject("victoryscreenBestScore");
				UpdateUIText("victoryscreenBestScore", std::format(L"Personal Best : {:.3f} sec", MoteurWindows::GetInstance().GetBestScore()));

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

			AudioManager::GetInstance().SetIsGameScreen(false);

			break;
		default:
			break;
		}

	}

	void UIManager::DetectClickOnButton(long x, long y) {
		for (const auto& pair : uiObjects) {
			if (pair.second->IsPressed(static_cast<float>(x) / width, static_cast<float>(y) / height))
				pair.second->f();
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
		VehiculeCamera& levelCam = CameraManager::GetInstance().GetLevelCamera();
		levelCam.Update();
		matViewProj = levelCam.GetMatViewProj();
		camPosition = levelCam.GetPosition();
		//MoteurWindows::GetInstance().GetDispositif()->ActiverDepthBuffer();
		if (!isDisplayed) return;
		const int currentLevel = VehicleManager::GetInstance().GetVehicle()->GetLevel();
		for (auto& obstacle : obstaclesMiniMap) {
			DirectXMeshObject* gameObjet = obstacle.first.get();
			const std::pair<int, int> turnInfos = obstacle.second;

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

	void UIManager::UpdateTimeHalfTurn() {
		const auto time = Chronometer::GetInstance().Elapsed();
		timeHalfTurnText->Ecrire(std::format(L"{:.3f} sec", time - timeHalfTurn));
		timeHalfTurn = time;
	}
} // namespace PM3D
