#pragma once
#include "Audio/AudioManager.h"
#include "Camera/CameraManager.h"
#include "Device/Device.h"
#include "Effects/PostFX/PostFXManager.h"
#include "GameObject/Vehicle/VehicleManager.h"
#include "Gameplay/BonusMalusManager.h"
#include "Input/InputManager.h"
#include "Light/LightManager.h"
#include "Light/TypeLight.h"
#include "Particle/ParticleManager.h"
#include "PhysX/PhysXManager.h"
#include "Render/RenderManager.h"
#include "Render/Texture/TextureManager.h"
#include "Resources/OBJLoaderManager.h"
#include "Space/SpaceManager.h"
#include "UI/ImGuiManager.h"
#include "UI/LoadingScreen.h"
#include "UI/UIManager.h"
#include "Utils/Constants.h"
#include "Utils/Profiler.h"
#include "Utils/Singleton.h"
#include "Utils/util.h"

#include <ImGui/imgui.h>
#include <ImGui/imgui_impl_dx11.h>
#include <ImGui/imgui_impl_win32.h>

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <memory>

namespace RocketRace
{
	enum GameState { TITLESCREEN, COUNTDOWN, GAME, PAUSE, ENDSCREEN, LOADING };
	//
	//   TEMPLATE : Moteur
	//
	template <class T, class TDeviceClass> class Engine : public CSingleton<T>
	{
	public:
		// Getters
		TDeviceClass* GetDevice() noexcept { return pDevice.get(); }

		GameState GetGameState() noexcept { return gameState; }
		void SetGameState(GameState _gameState) noexcept {
			gameState = _gameState; 
		}

		void SetIsNight(bool _isNight) noexcept { isNight = _isNight; }
		bool GetIsNight() noexcept { return isNight; }

	protected: 
		int64_t NextTime = 0;							//
		int64_t PreviousCounterTime = 0;					//	Variables pour le temps de l’animation 
		virtual int64_t GetTimeSpecific() const = 0;		//

		virtual bool RunSpecific() = 0; // Spécifiques - Doivent être implantés
		virtual int InitializeSpecific() = 0;
		virtual float GetTimeIntervalsInSec(int64_t start, int64_t stop) const = 0;
		virtual std::unique_ptr<TDeviceClass> CreateDeviceSpecific(const CDS_MODE cdsMode) = 0;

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

		std::unique_ptr<TDeviceClass> pDevice = nullptr;			// Le dispositif de rendu

		GameState gameState = TITLESCREEN;
		bool bLoop = true;
		float bestScore = 0 ;
		bool isNight = false;
	public:

	// ==================================================================================================================================================== //
	// ================================================================== INITIALISATION ================================================================== //
	// ==================================================================================================================================================== //

		bool Initialize() {
			PROFILE_BEGIN("INIT");
			std::srand(static_cast<unsigned>(std::time(0)));			// Pour générer des nombres aléatoires

			InitializeSpecific();									// Initialisations propre à la plateforme

			pDevice = CreateDeviceSpecific(CDS_FULL_SCREEN);		// Initialisation du dispositif de rendu

			InitRandom();

			LoadingScreen::GetInstance().Init();

			pDevice->Present();
			ReadScore();
			OBJLoaderManager::GetInstance().InitLoaders();			// Initialisation de tous les chargeurs OBJ redondant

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

			NextTime = GetTimeSpecific();							// Initialisation du temps de l'animation
			PreviousCounterTime = NextTime; 						// Initialisation du temps de l'animation
			LoadingScreen::GetInstance().Quit();
			RenderScene();												// Preparation de la première image								

			return true;
		}

	// ==================================================================================================================================================== //
	// ====================================================================== RUNNING ===================================================================== //
	// ==================================================================================================================================================== //

		void Run() {
			while (bLoop) {
				UpdateFrame();
			}
			Cleanup();	// Avant la fin de main : les managers (static locales) sont détruits avant WindowsEngine
		}
		void SaveScore(float score) {
			if (score > bestScore) {
				std::ofstream fs(UserDataDir() / L"save.bin", std::ios::out | std::ios::binary | std::ios::trunc);
				fs.write(reinterpret_cast<const char*>(&score), sizeof score);
				fs.close();
				bestScore = score;
			}
		}

		void ReadScore() {

			std::ifstream inFile(UserDataDir() / L"save.bin", std::ios::binary);
			if (!inFile) {
				bestScore = 0;
				return ;  // Binary file doesn't exist
			}

			// Deserialize positions
			inFile.read(reinterpret_cast<char*>(&bestScore), sizeof(bestScore));
		}

		float GetBestScore() noexcept { return bestScore; }

	protected:
		void UpdateFrame(bool earlyPresent = true) {
			RunSpecific(); // Propre à la plateforme - (Conditions d'arrêt, interface, messages)

			if (bLoop) {
				Animation(earlyPresent);
			}
		}

	private:
		void Animation(bool earlyPresent = true) {
			const int64_t CurrentCounterTime = GetTimeSpecific();	// Méthode pour lire l’heure et calculer le temps écoulé
			const float ElapsedTime = GetTimeIntervalsInSec(PreviousCounterTime, CurrentCounterTime);

			if (ElapsedTime > FRAME_INTERVAL) {
				PROFILE_BEGIN("1 FRAME");
				if (earlyPresent)
					pDevice->Present();

				UpdateScene(ElapsedTime);	// On met à jour la scène

				RenderScene();				// On rend l’image sur la surface de travail (tampon d’arrière plan) 

				if (!earlyPresent)
					pDevice->Present(); // Utile pendant les resize de fenêtre

				PreviousCounterTime = CurrentCounterTime; // Calcul du temps du prochain affichage
				PROFILE_END("1 FRAME");
			}
		}

		void UpdateScene(float ElapsedTime) {
			PROFILE("UPDATE");

			BonusMalusManager::GetInstance().Update();			// On met à jour les bonus/malus

			UpdateInputs();

			VehicleManager::GetInstance().HandleInput();
			UIManager::GetInstance().HandleInputs();

			if (gameState == GAME || gameState == COUNTDOWN) {
				CameraManager::GetInstance().HandleCameras(ElapsedTime);
				LightManager::GetInstance().Update();				// On met à jour les lumières
			}

			if (gameState == GAME) {
				PhysXManager::GetInstance().StepPhysics(true);		// On simule la physique
				SpaceManager::GetInstance().Update();				// On met à jour la scène
				ParticleManager::GetInstance().Update();			// On met à jour les particules
			}

			AudioManager::GetInstance().Update();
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

				MidRenderShadowMaps(STypeLight::HEADLIGHT_L);
				if (isNight) SpaceManager::GetInstance().DrawShadowMap(STypeLight::HEADLIGHT_L); // On dessine la scène

				MidRenderShadowMaps(STypeLight::HEADLIGHT_R);
				if (isNight) SpaceManager::GetInstance().DrawShadowMap(STypeLight::HEADLIGHT_R); // On dessine la scène

				MidRenderShadowMaps(STypeLight::PROJ_L);
				SpaceManager::GetInstance().DrawShadowMap(STypeLight::PROJ_L); // On dessine la scène

				MidRenderShadowMaps(STypeLight::PROJ_R);
				SpaceManager::GetInstance().DrawShadowMap(STypeLight::PROJ_R); // On dessine la scène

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
			InputManager::GetInstance().ReadKeyboardState();
			InputManager::GetInstance().ReadMouseState();
			return true;
		}

	// ==================================================================================================================================================== //
	// ====================================================================== CLEANUP ===================================================================== //
	// ==================================================================================================================================================== //

	public:
		virtual ~Engine() = default;

	private:
		void Cleanup() {

			//UIManager::GetInstance().Cleanup();			// On passe par les destructeurs
			//ShaderManager::GetInstance().Cleanup();		// On passe par les destructeurs
			PostFXManager::GetInstance().Cleanup();
			SpaceManager::GetInstance().Cleanup();
			VehicleManager::GetInstance().CleanUp();
			PhysXManager::GetInstance().CleanupPhysics(true);
			RenderManager::GetInstance().Cleanup();
			CameraManager::GetInstance().Cleanup();
			TextureManager::GetInstance().Cleanup();
			AudioManager::GetInstance().Cleanup();
			ImGuiManager::GetInstance().Cleanup();
		}
	};
} // namespace RocketRace