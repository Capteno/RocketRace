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
#include "ImGuiManager.h"
#include "VehicleManager.h"
#include "SpaceManager.h"

#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

#include <xaudio2.h>
#pragma comment(lib, "xaudio2.lib")

#include "Constantes.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <functional>
#include <algorithm>

namespace PM3D
{
	enum GameState { TITLESCREEN, GAME, PAUSE, ENDSCREEN };
//
//   TEMPLATE : Moteur
//
template <class T, class TClasseDispositif> class Moteur : public CSingleton<T>
{
public:
	IXAudio2* pXAudio2 = nullptr;
	IXAudio2MasteringVoice* pMasterVoice = nullptr;
	IXAudio2SourceVoice* pSourceVoice = nullptr;
	BYTE* pAudioData = nullptr; // Les données audio chargées
	DWORD audioDataSize = 0;    // Taille des données audio

	bool ChargerFichierWAV(const char* filename) {
		std::ifstream file(filename, std::ios::binary);
		if (!file) {
			return false;
		}

		// Lire le fichier WAV (simplifié pour PCM standard)
		file.seekg(0, std::ios::end);
		std::streamsize fileSize = file.tellg();
		file.seekg(0, std::ios::beg);

		std::vector<BYTE> fileBuffer(fileSize);
		if (!file.read(reinterpret_cast<char*>(fileBuffer.data()), fileSize)) {
			return false;
		}

		// Vérifier l'en-tête (RIFF, WAVE, fmt, etc.)
		BYTE* ptr = fileBuffer.data();
		if (std::memcmp(ptr, "RIFF", 4) != 0 || std::memcmp(ptr + 8, "WAVE", 4) != 0) {
			return false;
		}

		// Trouver le chunk 'data'
		DWORD dataOffset = 0;
		DWORD chunkSize = 0;
		for (DWORD i = 12; i < fileSize; i += 8 + chunkSize) {
			chunkSize = *reinterpret_cast<DWORD*>(ptr + i + 4);
			if (std::memcmp(ptr + i, "data", 4) == 0) {
				dataOffset = i + 8;
				break;
			}
		}

		if (dataOffset == 0) {
			return false;
		}

		// Sauvegarder les données audio
		audioDataSize = chunkSize;
		pAudioData = new BYTE[audioDataSize];
		std::memcpy(pAudioData, ptr + dataOffset, audioDataSize);

		return true;
	}


	// Getters
	TClasseDispositif* GetDispositif() { return pDispositif; }

	GameState GetGameState() { return gameState; }
	void SetGameState(GameState _gameState) { 
		gameState = _gameState; 
	}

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

	virtual void BeginRenderShadowMap() = 0;
	virtual void EndRenderShadowMap() = 0;

	TClasseDispositif* pDispositif = nullptr;			// Le dispositif de rendu

	GameState gameState = TITLESCREEN;
	bool bBoucle = true;

public:

// ==================================================================================================================================================== //
// ================================================================== INITIALISATION ================================================================== //
// ==================================================================================================================================================== //

	bool Initialisations() {
		std::srand(static_cast<unsigned>(std::time(0)));			// Pour générer des nombres aléatoires

		InitialisationsSpecific();									// Initialisations propre à la plateforme

		pDispositif = CreationDispositifSpecific(CDS_FENETRE);		// Initialisation du dispositif de rendu

		ChargeurOBJManager::GetInstance().InitChargeurs();			// Initialisation de tous les chargeurs OBJ redondant

		PhysXManager::GetInstance().InitPhysics(true);				// Initialisation de PhysX
		
		VehicleManager::GetInstance().Init();						// Initialisation du véhicule
		SpaceManager::GetInstance().Init();							// Initialisation de l'ensemble de l'espace (la scene)
		
		CameraManager::GetInstance().Init();						// Initialisation de la caméra
		
		UIManager::GetInstance().Init();							// Initialisation de l'interface utilisateur
		//Deplacé dans l'uiManager pour que le chrono ne demarre pas au menu principal
		//Chronometer::GetInstance().Start();						// Démarrage du chronomètre	
		ImGuiManager::GetInstance().Init();							// Initialisation de l'interface graphique




		//// Initialisation XAudio2
		//HRESULT hr = XAudio2Create(&pXAudio2, 0);
		//if (FAILED(hr)) {
		//	return false;
		//}

		//hr = pXAudio2->CreateMasteringVoice(&pMasterVoice);
		//if (FAILED(hr)) {
		//	return false;
		//}

		//// Charger un fichier WAV
		//if (!ChargerFichierWAV("Sons\\OST.wav")) {
		//	return false;
		//}

		//// Créer une source voice
		//WAVEFORMATEX waveFormat = {}; // Format audio chargé avec ChargerFichierWAV
		//waveFormat.wFormatTag = WAVE_FORMAT_PCM;
		//waveFormat.nChannels = 2; // Stéréo
		//waveFormat.nSamplesPerSec = 44100;
		//waveFormat.wBitsPerSample = 16;
		//waveFormat.nBlockAlign = (waveFormat.nChannels * waveFormat.wBitsPerSample) / 8;
		//waveFormat.nAvgBytesPerSec = waveFormat.nSamplesPerSec * waveFormat.nBlockAlign;

		//hr = pXAudio2->CreateSourceVoice(&pSourceVoice, &waveFormat);
		//if (FAILED(hr)) {
		//	return false;
		//}

		//// Préparer un buffer audio
		//XAUDIO2_BUFFER buffer = {};
		//buffer.AudioBytes = audioDataSize;
		//buffer.pAudioData = pAudioData;
		//buffer.Flags = XAUDIO2_END_OF_STREAM;

		//hr = pSourceVoice->SubmitSourceBuffer(&buffer);
		//if (FAILED(hr)) {
		//	return false;
		//}

		//// Jouer le son
		//hr = pSourceVoice->Start(0);
		//if (FAILED(hr)) {
		//	return false;
		//}





		TempsSuivant = GetTimeSpecific();							// Initialisation du temps de l'animation
		TempsCompteurPrecedent = TempsSuivant; 						// Initialisation du temps de l'animation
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

protected:
	void UpdateFrame(bool earlyPresent = true) {
		RunSpecific(); // Propre à la plateforme - (Conditions d'arrêt, interface, messages)

		if (bBoucle) {
			const int64_t TempsCompteurCourant = GetTimeSpecific();
			const double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

			CameraManager::GetInstance().HandleCameras(TempsEcoule);

			Animation(earlyPresent);
		}
	}

private:
	void Animation(bool earlyPresent = true) {
		const int64_t TempsCompteurCourant = GetTimeSpecific();	// Méthode pour lire l’heure et calculer le temps écoulé
		const double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

		if (TempsEcoule > ECART_TEMPS) {

			UpdateInputs();

			if (earlyPresent)
				pDispositif->Present();
			
			VehicleManager::GetInstance().HandleInput();
			UIManager::GetInstance().HandleInputs();

			if (gameState == GAME) {
				//SpaceManager::GetInstance().UpdateActorsPhysX();	// On met à jour les acteurs physiques
				PhysXManager::GetInstance().StepPhysics(true);		// On simule la physique
				SpaceManager::GetInstance().Update();				// On met à jour la scène
				SpaceManager::GetInstance().Anime(TempsEcoule);		// On anime la scène
				CameraManager::GetInstance().ExtractFrustumPlanes(CameraManager::GetInstance().GetCurrentCamera()->GetMatViewProj()); // update frustrum plane
			}
			UIManager::GetInstance().UpdateUI();
			
			RenderScene(); // On rend l’image sur la surface de travail (tampon d’arrière plan) 

			if (!earlyPresent)
				pDispositif->Present(); // Utile pendant les resize de fenêtre

			TempsCompteurPrecedent = TempsCompteurCourant; // Calcul du temps du prochain affichage
			
		}
	}
	
	// Fonctions spécifiques au rendu et à la présentation de la scène 
	bool RenderScene() {
		BeginRenderShadowMap();

		SpaceManager::GetInstance().DrawShadowMap(); // On dessine la scène

		EndRenderShadowMap();




		BeginRenderSceneSpecific();

		SpaceManager::GetInstance().Draw(); // On dessine la scène
		UIManager::GetInstance().GetMesh()->Draw(); // On dessine l'interface utilisateur
		ImGuiManager::GetInstance().Draw();
		//RenderManager::GetInstance().RenderScene();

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
		//UIManager::GetInstance().Cleanup();
		SpaceManager::GetInstance().Cleanup();
		PhysXManager::GetInstance().CleanupPhysics(true);
		VehicleManager::GetInstance().CleanUp();
		RenderManager::GetInstance().Cleanup();
		CameraManager::GetInstance().Cleanup();
		TextureManager::GetInstance().Cleanup();
		ImGuiManager::GetInstance().Cleanup();
		
		if (pDispositif) { // Détruire le dispositif 
			delete pDispositif;
			pDispositif = nullptr;
		}
	}
};
} // namespace PM3D