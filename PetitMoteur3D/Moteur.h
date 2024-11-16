#pragma once
#include "Singleton.h"
#include "Dispositif/Dispositif.h"

#include "Box.h"
#include "Skybox.h"
#include "Sphere.h"
#include "Terrain.h"
#include "AfficheurSprite.h"
#include "AfficheurTexte.h"

#include "TextureManager.h" 
#include "Camera.h" 
#include "VehiculeCamera.h" 
#include "CameraManager.h"

#include "InputManager.h" 
#include "ChargeurOBJ.h" 
#include "Chronometer.h" 

#include "GameObject/TypeObject.h"
#include "ObjetMesh.h"
#include "GameObject/DynamicMeshObject.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/DirectXMeshObject.h"
#include "GameObject/Vehicle.h"
#include "Planet.h"

#include "PhysXManager.h"
#include "RenderManager.h"
#include "UIManager.h"
#include "ImGuiManager.h"
#include "VehicleManager.h"
#include "SpaceManager.h"

#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

#include "Constantes.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <functional>

namespace PM3D
{
//
//   TEMPLATE : Moteur
//
template <class T, class TClasseDispositif> class Moteur : public CSingleton<T>
{
public:

	// Getters
	TClasseDispositif* GetDispositif() { return pDispositif; }

	bool IsGamePaused() { return is_paused; }
	void SetGameState(bool _gameState) { is_paused = _gameState; }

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

	TClasseDispositif* pDispositif = nullptr;			// Le dispositif de rendu

	bool is_paused = false;
	bool bBoucle = true;
public:


// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //

	bool Initialisations() {
		InitialisationsSpecific();									// Initialisations propre à la plateforme

		pDispositif = CreationDispositifSpecific(CDS_FENETRE);		// Initialisation du dispositif de rendu

		PhysXManager::GetInstance().InitPhysics(true);				// Initialisation de PhysX
		
		VehicleManager::GetInstance().Init();						// Initialisation du véhicule
		SpaceManager::GetInstance().Init();							// Initialisation de l'ensemble de l'espace (la scene)
		
		CameraManager::GetInstance().Init();						// Initialisation de la caméra
		
		UIManager::GetInstance().Init();							// Initialisation de l'interface utilisateur
		Chronometer::GetInstance().Start();							// Démarrage du chronomètre	
		ImGuiManager::GetInstance().Init();							// Initialisation de l'interface graphique	

		InitAnimation();											// Initialisation des paramètres de l'animation et préparation de la première image

		return true;
	}

private:

	bool InitAnimation() {
		TempsSuivant = GetTimeSpecific();
		TempsCompteurPrecedent = TempsSuivant;
		RenderScene(); // première Image
		return true;
	}


// ==================================================================================================================================================== //
// ====================================================================== RUNNING ===================================================================== //
// ==================================================================================================================================================== //


public:
	void Run() {
		while (bBoucle) {
			UpdateFrame();
		}
	}

protected:

	void UpdateFrame() {
		RunSpecific(); // Propre à la plateforme - (Conditions d'arrêt, interface, messages)

		if (bBoucle) {
			const int64_t tempsCompteurCourant = GetTimeSpecific();
			const double tempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, tempsCompteurCourant);

			CameraManager::GetInstance().HandleCameras(tempsEcoule);

			Animation();
		}
	}

private:
	// 
	// FONCTION : Animation 
	// 
	void Animation() {
		const int64_t TempsCompteurCourant = GetTimeSpecific();	// Méthode pour lire l’heure et calculer le temps écoulé
		const double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

		if (TempsEcoule > ECART_TEMPS) {

			VehicleManager::GetInstance().HandleInput();
			UIManager::GetInstance().HandleInputs();
			UpdateInputs();

			if (!is_paused) {
				PhysXManager::GetInstance().StepPhysics(true); // On simule la physique
				AnimeScene(TempsEcoule); // On prépare la prochaine image 
			}

			UIManager::GetInstance().UpdateUI();
			RenderScene(); // On rend l’image sur la surface de travail (tampon d’arrière plan) 
			ImGuiManager::GetInstance().Draw();

			TempsCompteurPrecedent = TempsCompteurCourant; // Calcul du temps du prochain affichage
			pDispositif->Present();	// DOIT RESTER A LA FIN
		}
	}

protected:
	
	// Fonctions spécifiques au rendu et à la présentation de la scène 
	bool RenderScene() {
		BeginRenderSceneSpecific();

		RenderManager::GetInstance().RenderScene();

		EndRenderSceneSpecific();
		return true;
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

		ImGuiManager::GetInstance().Cleanup();
		PhysXManager::GetInstance().CleanupPhysics(true);

		if (pDispositif) { // Détruire le dispositif 
			delete pDispositif;
			pDispositif = nullptr;
		}
	}
};
} // namespace PM3D