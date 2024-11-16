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
//   BUT : Template servant à construire un objet Moteur qui implantera les
//         aspects "génériques" du moteur de jeu
//
//   COMMENTAIRES :
//
//        Comme plusieurs de nos objets représenteront des éléments uniques 
//        du système (ex: le moteur lui-même, le lien vers 
//        le dispositif Direct3D), l'utilisation d'un singleton 
//        nous simplifiera plusieurs aspects.
//
template <class T, class TClasseDispositif> class Moteur : public CSingleton<T>
{
public:
	// ... //

protected: 
	int64_t TempsSuivant = 0;							//
	int64_t TempsCompteurPrecedent = 0;					//	Variables pour le temps de l’animation 
	virtual int64_t GetTimeSpecific() const = 0;		//

	TClasseDispositif* pDispositif = nullptr;			// Le dispositif de rendu 
	TextureManager texturesManager;				// Le gestionnaire de texture 
	InputManager inputManager;						// Le gestionnaire de saisie


	// Pour le texte
	std::unique_ptr<AfficheurTexte> pTexte1;
	std::wstring str;
	std::unique_ptr<Gdiplus::Font> pPolice;

	Planet* pPlanet = new Planet();

private:
	// ... //

public:
	bool is_paused = false;

	virtual void Run() {
		bool bBoucle = true;

		while (bBoucle) {
			bBoucle = RunSpecific(); // Propre à la plateforme - (Conditions d'arrêt, interface, messages)

			if (bBoucle) {
				bBoucle = UpdateFrame();
			}
		}
	}

	bool UpdateFrame() {
		const int64_t tempsCompteurCourant = GetTimeSpecific();
		const double tempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, tempsCompteurCourant);

		CameraManager::GetInstance().HandleCameras(inputManager, tempsEcoule);

		//UpdateInputs();
		bool bBoucle = Animation();
		

		return bBoucle;
	}

	virtual bool Initialisations() {
		InitialisationsSpecific(); // Propre à la plateforme
		pDispositif = CreationDispositifSpecific(CDS_FENETRE); // Initialisation du dispositif de rendu
		PhysXManager::GetInstance().InitPhysics(true);	// Initialisation de tout les paramètres de PhysX
		
		pPlanet->InitPlanet();
		InitScene(); // Initialisation de la scène 

		InitAnimation(); // Initialisation des paramètres de l'animation et préparation de la première image

		ImGuiManager::GetInstance().Init();

		Chronometer::GetInstance().Start();

		return true;
	}

	// 
	// FONCTION : Animation 
	// 
	// BUT : Fonction responsable de l’animation générale 
	// de la scène 
	// 
	// NOTES : 
	// D’autres animations (autres que 3D) pourront aussi 
	// être appelées ici 
	// 
	// L’animation est optimisée pour les systèmes moins rapides 
	// c.-à-d. qu’elle effectue la présentation dès le début puis 
	// Construis la prochaine image. 
	// 
	virtual bool Animation() {
		const int64_t TempsCompteurCourant = GetTimeSpecific();	// Méthode pour lire l’heure et calculer le temps écoulé
		const double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

		// ===================================================== TEST DEPLACEMENT VEHICULE =================================== //
		Vehicle* pVehicle = PhysXManager::GetInstance().GetVehicleObject();
		if (TempsEcoule > ECART_TEMPS) {
			if (CameraManager::GetInstance().GetCurrentCameraType() != FREE) {
				if ((InputManager::GetInstance()->ToucheAppuyee(DIK_W) || InputManager::GetInstance()->ToucheAppuyee(DIK_Z))) {
					auto i = InputManager::GetInstance();
					pVehicle->SetPressKeyAccel(true);
				}
				else {
					pVehicle->SetPressKeyAccel(false);
				}
				if (InputManager::GetInstance()->ToucheAppuyee(DIK_S)) {
					pVehicle->SetPressKeyBrake(true);
				}
				else {
					pVehicle->SetPressKeyBrake(false);
				}
				if (InputManager::GetInstance()->ToucheAppuyee(DIK_A) || InputManager::GetInstance()->ToucheAppuyee(DIK_Q)) {
					pVehicle->SetPressKeyLeft(true);
				}
				else {
					pVehicle->SetPressKeyLeft(false);
				}
				if (InputManager::GetInstance()->ToucheAppuyee(DIK_D)) {
					pVehicle->SetPressKeyRight(true);
				}
				else {
					pVehicle->SetPressKeyRight(false);
				}
			}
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
		return true;
	}

	// Getters
	TextureManager& GetTextureManager() { return TextureManager::GetInstance(); }
	InputManager& GetinputManager() { return inputManager; }
	TClasseDispositif* GetDispositif() { return pDispositif; }
	Planet* GetPlanet() { return pPlanet; }

protected:
	virtual ~Moteur() {
		Cleanup();
	};

	virtual bool InitAnimation() {
		UpdateInputs();
		TempsSuivant = GetTimeSpecific();
		TempsCompteurPrecedent = TempsSuivant;
		RenderScene(); // première Image
		return true;
	}

	virtual bool InitScene() {
		if (!InitObjets()) return 1;

		// Ajustement du ratio par rapport à la taille de la fenêtre
		const float width = static_cast<float>(pDispositif->GetLargeur());
		const float height = static_cast<float>(pDispositif->GetHauteur());

		Vehicle* pVehicle = PhysXManager::GetInstance().GetVehicleObject();
		CameraManager::GetInstance().InitCameras(width, height, pVehicle->GetVehicle()->mPhysXState.physxActor.rigidBody);

		return true;
	}

	bool InitObjets() {
		// =============== Skybox ===============
		// Création du mesh
		auto pSkybox = std::make_unique<Skybox>(20.0f, 20.0f, 20.0f, pDispositif);
		pSkybox->SetTexture(texturesManager.GetNewTexture2(L"Textures/skymap2.dds", pDispositif)); // RENOMMER GETNEWTEXTURE2

		// Création de l'objet DirectXMeshObject
		DirectXMeshObject* pObjectSkybox = new DirectXMeshObject(std::move(pSkybox), SWhenRendSimul::eAlwaysRendSimul);

		// ================================================================ VEHICULE MANAGER ============================================================================== //
		// Création du mesh
		ChargeurOBJ chargeurCar;
		chargeurCar.Chargement(ParametresChargement{ "car.obj", ".\\modeles\\" });

		std::unique_ptr<ObjetMesh> pCar = std::make_unique<ObjetMesh>(chargeurCar, pDispositif);
		pCar->UpdateMatScaling(XMMatrixScaling(2.0f, 2.0f, 2.0f));
		pCar->UpdateMatTranslation(XMMatrixTranslation(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z));

		// Création du Vehicle
		Vehicle* pVehicle = new Vehicle(std::move(pCar));
		

		//Création de l'UI
		UIManager::GetInstance().InitUI();
		return true;
	}

	// Fonctions spécifiques au rendu et à la présentation de la scène 
	virtual bool RenderScene() {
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

	virtual void Cleanup() {

		ImGuiManager::GetInstance().Cleanup();

		PhysXManager::GetInstance().CleanupPhysics(true);

		if (pDispositif) { // Détruire le dispositif 
			delete pDispositif;
			pDispositif = nullptr;
		}
	}

	virtual bool RunSpecific() = 0; // Spécifiques - Doivent être implantés
	virtual int InitialisationsSpecific() = 0;
	virtual double GetTimeIntervalsInSec(int64_t start, int64_t stop) const = 0;
	virtual TClasseDispositif* CreationDispositifSpecific(const CDS_MODE cdsMode) = 0;
	virtual void BeginRenderSceneSpecific() = 0;
	virtual void EndRenderSceneSpecific() = 0;

};
} // namespace PM3D