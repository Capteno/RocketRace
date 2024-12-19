#pragma once
#include "Singleton.h"
#include "Dispositif/Dispositif.h"

#include "StormMesh.h"
#include "Skybox.h"
#include "AfficheurSprite.h"
#include "AfficheurTexte.h"

#include "TextureManager.h" 
#include "Camera.h" 
#include "VehiculeCamera.h" 
#include "CameraManager.h"
#include "ChargeurOBJManager.h"

#include "InputManager.h" 
#include "ChargeurOBJ.h" 
#include "Chronometer.h" 

#include "GameObject/TypeObject.h"
#include "ObjetMesh.h"
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/DirectXMeshObject.h"
#include "GameObject/Vehicle.h"

#include "PhysXManager.h"
#include "RenderManager.h"
#include "UIManager.h"
#include "ParticleManager.h"
#include "LoadingScreen.h"
#include "ImGuiManager.h"
#include "VehicleManager.h"
#include "SpaceManager.h"
#include "LightManager.h"
#include "AudioManager.h"
#include "ShaderManager.h"
#include "PostFXManager.h"
#include "BonusMalusManager.h"

#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

#include "Constantes.h"

#include "Profiler.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <functional>
#include <algorithm>

namespace PM3D
{
	enum GameState { TITLESCREEN, COUNTDOWN, GAME, PAUSE, ENDSCREEN, LOADING };
//
//   TEMPLATE : Moteur
//
template <class T, class TClasseDispositif> class Moteur : public CSingleton<T>
{
public:
	// Getters
	TClasseDispositif* GetDispositif() { return pDispositif; }

	GameState GetGameState() { return gameState; }
	void SetGameState(GameState _gameState) { 
		gameState = _gameState; 
	}

	void SetIsNight(bool _isNight) { isNight = _isNight; }
	bool GetIsNight() { return isNight; }

protected: 
	int64_t TempsSuivant = 0;							//
	int64_t TempsCompteurPrecedent = 0;					//	Variables pour le temps de l’animation 
	virtual int64_t GetTimeSpecific() const = 0;		//

	virtual bool RunSpecific() = 0; // Spécifiques - Doivent être implantés
	virtual int InitialisationsSpecific() = 0;
	virtual double GetTimeIntervalsInSec(int64_t start, int64_t stop) const = 0;
	virtual TClasseDispositif* CreationDispositifSpecific(const CDS_MODE cdsMode) = 0;

	virtual void BeginRenderSceneSpecific() = 0;
	virtual void EndRenderSceneSpecific() = 0;

	virtual void BeginRenderShadowMaps() = 0;
	virtual void MidRenderShadowMaps(STypeLight::Enum typeLight) = 0;
	virtual void EndRenderShadowMaps() = 0;

	virtual void BeginRenderMiniMap() = 0;
	virtual void EndRenderMiniMap() = 0;

	virtual void BeginRenderTransparent() = 0;
	virtual void EndRenderTransparent() = 0;

	virtual void InitRandom() = 0;

	TClasseDispositif* pDispositif = nullptr;			// Le dispositif de rendu

	GameState gameState = TITLESCREEN;
	bool bBoucle = true;
	double bestScore = 0 ;
	bool isNight = false;
public:

// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //

	bool Initialisations() {
		PROFILE_BEGIN("INIT");
		std::srand(static_cast<unsigned>(std::time(0)));			// Pour générer des nombres aléatoires

		InitialisationsSpecific();									// Initialisations propre à la plateforme

		pDispositif = CreationDispositifSpecific(CDS_FENETRE);		// Initialisation du dispositif de rendu

		InitRandom();

		LoadingScreen::GetInstance().Init();

		pDispositif->Present();
		ReadScore();
		ChargeurOBJManager::GetInstance().InitChargeurs();			// Initialisation de tous les chargeurs OBJ redondant
		
		PhysXManager::GetInstance().InitPhysics(true);				// Initialisation de PhysX

		PostFXManager::GetInstance().Init();
		
		VehicleManager::GetInstance().Init();						// Initialisation du véhicule
		SpaceManager::GetInstance().Init();							// Initialisation de l'ensemble de l'espace (la scene)

		CameraManager::GetInstance().Init();						// Initialisation de la caméra
		LightManager::GetInstance().Init();							// Initialisation des lumières

		ParticleManager::GetInstance().Init();						// Initialisation des systemes de particules
		UIManager::GetInstance().Init();							// Initialisation de l'interface utilisateur

		BonusMalusManager::GetInstance().Init();					// Initialisation des bonus/malus

		ImGuiManager::GetInstance().Init();							// Initialisation de l'interface graphique

		AudioManager::GetInstance().Init();							// Initialisation du moteur audio

		PROFILE_END("INIT");

		PROFILE_BEGIN("1 FRAME");
		PROFILE_END("1 FRAME");

		TempsSuivant = GetTimeSpecific();							// Initialisation du temps de l'animation
		TempsCompteurPrecedent = TempsSuivant; 						// Initialisation du temps de l'animation
		LoadingScreen::GetInstance().Quit();
		RenderScene();												// Preparation de la première image								

		return true;
	}

// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //

	void Run() {
		while (bBoucle) {
			UpdateFrame();
		}
	}
	void SaveScore(double score) {
		if (score > bestScore) {
			std::ofstream fs("save.bin", std::ios::out | std::ios::binary | std::ios::trunc);
			fs.write(reinterpret_cast<const char*>(&score), sizeof score);
			fs.close();
			bestScore = score;
		}
	}

	void ReadScore() {

		std::ifstream inFile("save.bin", std::ios::binary);
		if (!inFile) {
			bestScore = 0;
			return ;  // Binary file doesn't exist
		}

		// Deserialize positions
		inFile.read(reinterpret_cast<char*>(&bestScore), sizeof(bestScore));
	}

	double GetBestScore() { return bestScore; }

protected:
	void UpdateFrame(bool earlyPresent = true) {
		RunSpecific(); // Propre à la plateforme - (Conditions d'arrêt, interface, messages)

		if (bBoucle) {
			Animation(earlyPresent);
		}
	}

private:
	void Animation(bool earlyPresent = true) {
		const int64_t TempsCompteurCourant = GetTimeSpecific();	// Méthode pour lire l’heure et calculer le temps écoulé
		const double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

		if (TempsEcoule > ECART_TEMPS) {
			PROFILE_BEGIN("1 FRAME");
			if (earlyPresent)
				pDispositif->Present();

			UpdateScene(TempsEcoule);	// On met à jour la scène
			
			RenderScene();				// On rend l’image sur la surface de travail (tampon d’arrière plan) 

			if (!earlyPresent)
				pDispositif->Present(); // Utile pendant les resize de fenêtre

			TempsCompteurPrecedent = TempsCompteurCourant; // Calcul du temps du prochain affichage
			PROFILE_END("1 FRAME");
		}
	}
	
	void UpdateScene(float TempsEcoule) {
		PROFILE("UPDATE");

		BonusMalusManager::GetInstance().Update();			// On met à jour les bonus/malus

		UpdateInputs();

		VehicleManager::GetInstance().HandleInput();
		UIManager::GetInstance().HandleInputs();

		if (gameState == COUNTDOWN || gameState == GAME) {
			CameraManager::GetInstance().HandleCameras(TempsEcoule);
		}
		

		if (gameState == GAME) {
			PhysXManager::GetInstance().StepPhysics(true);		// On simule la physique
			SpaceManager::GetInstance().Update();				// On met à jour la scène
			SpaceManager::GetInstance().Anime(TempsEcoule);		// On anime la scène
			LightManager::GetInstance().Update();				// On met à jour les lumières
			ParticleManager::GetInstance().Update();			// On met à jour les particules
			
		}
		else {
			AudioManager::GetInstance().Update();
		}

		UIManager::GetInstance().UpdateUI();
	}

	void RenderScene() {
		PROFILE("RENDER");
		if (gameState == LOADING) {
			LoadingScreen::GetInstance().Draw();
			return;
		}

		if (gameState == GAME || gameState == PAUSE || gameState == COUNTDOWN) {

			// ===== Shadow Maps =====
			BeginRenderShadowMaps();

			MidRenderShadowMaps(STypeLight::SUN);
			SpaceManager::GetInstance().DrawShadowMap(STypeLight::SUN); // On dessine la scène

			MidRenderShadowMaps(STypeLight::MOON);
			SpaceManager::GetInstance().DrawShadowMap(STypeLight::MOON); // On dessine la scène

			MidRenderShadowMaps(STypeLight::SPOT1);
			SpaceManager::GetInstance().DrawShadowMap(STypeLight::SPOT1); // On dessine la scène

			MidRenderShadowMaps(STypeLight::SPOT2);
			SpaceManager::GetInstance().DrawShadowMap(STypeLight::SPOT2); // On dessine la scène

			MidRenderShadowMaps(STypeLight::SPOT3);
			SpaceManager::GetInstance().DrawShadowMap(STypeLight::SPOT3); // On dessine la scène

			MidRenderShadowMaps(STypeLight::HEADLIGHT_G);
			if (isNight) SpaceManager::GetInstance().DrawShadowMap(STypeLight::HEADLIGHT_G); // On dessine la scène

			MidRenderShadowMaps(STypeLight::HEADLIGHT_D);
			if (isNight) SpaceManager::GetInstance().DrawShadowMap(STypeLight::HEADLIGHT_D); // On dessine la scène

			MidRenderShadowMaps(STypeLight::PROJ_G);
			SpaceManager::GetInstance().DrawShadowMap(STypeLight::PROJ_G); // On dessine la scène

			MidRenderShadowMaps(STypeLight::PROJ_D);
			SpaceManager::GetInstance().DrawShadowMap(STypeLight::PROJ_D); // On dessine la scène

			EndRenderShadowMaps();
		}

		// ===== Scene & Post FX =====
		PostFXManager::GetInstance().BeginRenderPostFX();

		if (gameState == GAME || gameState == PAUSE || gameState == COUNTDOWN) {
			SpaceManager::GetInstance().Draw(); // On dessine la scène

			BeginRenderTransparent();
			SpaceManager::GetInstance().DrawTransparent();
			ParticleManager::GetInstance().Render(); // On dessine les particules
			EndRenderTransparent();

			PostFXManager::GetInstance().Apply(); // On applique les effets post rendu
		}

		PostFXManager::GetInstance().EndRenderPostFX();

		if (gameState == GAME || gameState == PAUSE || gameState == COUNTDOWN) {
			// ===== UI =====
			BeginRenderMiniMap();
			UIManager::GetInstance().UpdateMiniMap();
			EndRenderMiniMap();
		}
		
		UIManager::GetInstance().Render(); // On dessine l'interface utilisateur
		ImGuiManager::GetInstance().Draw();
	}

	bool UpdateInputs() {
		InputManager::GetInstance()->StatutClavier();
		InputManager::GetInstance()->SaisirEtatSouris();
		return true;
	}

	bool AnimeScene(float tempsEcoule) {
		PhysXManager::GetInstance().AnimeScene(tempsEcoule);
		RenderManager::GetInstance().AnimeScene(tempsEcoule);
		return true;
	}


// ==================================================================================================================================================== //
// ====================================================================== CLEANUP ===================================================================== //
// ==================================================================================================================================================== //

public:
	virtual ~Moteur() {
		Cleanup();
	};

private:
	void Cleanup() {

		//UIManager::GetInstance().Cleanup();			// On passe par les destructeurs
		//ShaderManager::GetInstance().Cleanup();		// On passe par les destructeurs
		PostFXManager::GetInstance().Cleanup();
		SpaceManager::GetInstance().Cleanup();
		PhysXManager::GetInstance().CleanupPhysics(true);
		VehicleManager::GetInstance().CleanUp();
		RenderManager::GetInstance().Cleanup();
		CameraManager::GetInstance().Cleanup();
		TextureManager::GetInstance().Cleanup();
		AudioManager::GetInstance().Cleanup();
		ImGuiManager::GetInstance().Cleanup();
		
		if (pDispositif) { // Détruire le dispositif 
			delete pDispositif;
			pDispositif = nullptr;
		}
	}
};
} // namespace PM3D