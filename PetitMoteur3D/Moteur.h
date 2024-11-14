#pragma once
#include "Singleton.h"
#include "Dispositif.h"

#include "Box.h"
#include "Skybox.h"
#include "Sphere.h"
#include "Terrain.h"
#include "AfficheurSprite.h"
#include "AfficheurTexte.h"

#include "GestionnaireDeTextures.h" 
#include "Camera.h" 
#include "VehiculeCamera.h" 
#include "CameraManager.h"

#include "DIManipulateur.h" 
#include "ChargeurOBJ.h" 
#include "Chronometer.h" 

#include "TypeObject.h"
#include "ObjetMesh.h"
#include "DynamicMeshObject.h"
#include "StaticMeshObject.h"
#include "DirectXMeshObject.h"
#include "Vehicle.h"
#include "Planet.h"

#include "PhysXManager.h"
#include "RenderManager.h"
#include "UIManager.h"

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
	GestionnaireDeTextures texturesManager;				// Le gestionnaire de texture 
	DIManipulateur inputManager;						// Le gestionnaire de saisie
	bool is_paused;
	// Pour le texte
	std::unique_ptr<AfficheurTexte> pTexte1;
	std::wstring str;
	std::unique_ptr<Gdiplus::Font> pPolice;

	Planet* pPlanet = new Planet();

private:
	// ... //

public:

	virtual void Run() {
		bool bBoucle = true;

		while (bBoucle) {
			bBoucle = RunSpecific(); // Propre à la plateforme - (Conditions d'arrêt, interface, messages)

			if (bBoucle) {
				const int64_t tempsCompteurCourant = GetTimeSpecific();
				const double tempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, tempsCompteurCourant);

				//UpdateInputs();
				bBoucle = Animation();
				CameraManager::GetInstance().HandleCameras(inputManager, tempsEcoule);
			}
		}
	}

	virtual int Initialisations() {
		InitialisationsSpecific(); // Propre à la plateforme
		pDispositif = CreationDispositifSpecific(CDS_FENETRE); // Initialisation du dispositif de rendu
		PhysXManager::GetInstance().InitPhysics(true);	// Initialisation de tout les paramètres de PhysX
		pPlanet->InitPlanet();
		is_paused = false;
		InitScene(); // Initialisation de la scène 
		InitAnimation(); // Initialisation des paramètres de l'animation et préparation de la première image

		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		ImGui_ImplWin32_Init(MoteurWindows::GetInstance().GetHWND());
		ImGui_ImplDX11_Init(GetDispositif()->GetD3DDevice(), GetDispositif()->GetImmediateContext());
		ImGui::StyleColorsDark();

		Chronometer::GetInstance().Start();

		return 0;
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
				if ((inputManager.ToucheAppuyee(DIK_W) || inputManager.ToucheAppuyee(DIK_Z))) {
					pVehicle->SetPressKeyAccel(true);
				}
				else {
					pVehicle->SetPressKeyAccel(false);
				}
				if (inputManager.ToucheAppuyee(DIK_S)) {
					pVehicle->SetPressKeyBrake(true);
				}
				else {
					pVehicle->SetPressKeyBrake(false);
				}
				if (inputManager.ToucheAppuyee(DIK_A) || inputManager.ToucheAppuyee(DIK_Q)) {
					pVehicle->SetPressKeyLeft(true);
				}
				else {
					pVehicle->SetPressKeyLeft(false);
				}
				if (inputManager.ToucheAppuyee(DIK_D)) {
					pVehicle->SetPressKeyRight(true);
				}
				else {
					pVehicle->SetPressKeyRight(false);
				}
			}
			if (inputManager.ToucheRelachee(DIK_ESCAPE)) {
				is_paused = !is_paused;
				if (is_paused) Chronometer::GetInstance().Pause();
				else Chronometer::GetInstance().Resume();
			}
			if (inputManager.ToucheRelachee(DIK_BACK) && is_paused) {
				PhysXManager::GetInstance().RespawnVehicle();
				is_paused = false;
			}
			if (inputManager.is_leftbutton_released()) {
				auto& etatSouris = inputManager.AncienEtatSouris();
				UIManager::GetInstance().DetectClickOnButton(inputManager.mouseX, inputManager.mouseY, 0);
			}	// Est-il temps de rendre l’image ?
			pDispositif->Present();	// Affichage optimisé 
			UpdateInputs();
			if (!is_paused) {
				PhysXManager::GetInstance().StepPhysics(true); // On simule la physique
				AnimeScene(TempsEcoule); // On prépare la prochaine image 
				UIManager::GetInstance().HideUIObject("pauseMenu");
				UIManager::GetInstance().HideUIObject("resumeButton");
				UIManager::GetInstance().HideUIObject("restartButton");
			}
			else {
				UIManager::GetInstance().ShowUIObject("pauseMenu");
				UIManager::GetInstance().ShowUIObject("resumeButton");
				UIManager::GetInstance().ShowUIObject("restartButton");
			}
			UIManager::GetInstance().UpdateUIObject("speed", std::to_wstring((int)abs(PhysXManager::GetInstance().GetVehicleObject()->GetCurrentSpeed())) + L" km/h");
			UIManager::GetInstance().UpdateUIObject("chrono", L"Elapsed Time : " + std::to_wstring((int)Chronometer::GetInstance().Elapsed()) + L" sec");

			RenderScene(); // On rend l’image sur la surface de travail (tampon d’arrière plan) 
			TempsCompteurPrecedent = TempsCompteurCourant; // Calcul du temps du prochain affichage




		////ImGui::ShowDemoWindow();

			
			//if (!is_paused) {
			//	ImGui_ImplDX11_NewFrame();
			//	ImGui_ImplWin32_NewFrame();
			//	ImGui::NewFrame();
			//	ImGui::SetNextWindowBgAlpha(0.0f); // Rendre l'arrière-plan de la fenêtre transparent
			//	ImGui::SetNextWindowPos(ImVec2(10, 10)); // Positionner la fenêtre (par exemple, en haut à gauche)
			//	ImGui::SetNextWindowSize(ImVec2(1000, 1000));
			//	ImGui::Begin("HUD", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBackground);

			//	//ImGui::SetWindowFontScale(2); 
			//	ImGui::Text("%.1f km/h", abs(PhysXManager::GetInstance().GetVehicleObject()->GetCurrentSpeed()));
			//	ImGui::Text("Elapsed Time : %.1f sec", Chronometer::GetInstance().Elapsed());

			//	// Fin de la fenêtre
			//	ImGui::End();
			//	ImGui::Render();
			//}
			//else {
			//	ImGui_ImplDX11_NewFrame();
			//	ImGui_ImplWin32_NewFrame();
			//	ImGui::NewFrame();
			//	ImVec2 center = ImGui::GetMainViewport()->GetCenter();
			//	ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
			//	ImGui::SetNextWindowSize(ImVec2(, 0));
			//	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.7, 0.7, 0.7, 0.5));
			//	ImGui::Begin("Pause Menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

			//	ImGui::PopStyleColor();
			//	ImGui::SetWindowFontScale(3);
			//	//ImGuiStyle& style = ImGui::GetStyle();

			//	//float size = ImGui::CalcTextSize("MENU PAUSE").x + style.FramePadding.x * 2.0f;
			//	//float avail = ImGui::GetContentRegionAvail().x;
			//	//float off = (avail - size) * 0.5; //0.5 pour centrer
			//	//if (off > 0.0f)
			//	//	ImGui::SetCursorPosX(ImGui::GetCursorPosX() + off);

			//	ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(0, 0, 0, 255));
			//	ImGui::Text("MENU PAUSE");
			//	ImGui::PopStyleColor();
			//	if (ImGui::Button("RESUME")) {
			//		is_paused = false;
			//		Chronometer::GetInstance().Resume();
			//	}
			//	if (ImGui::Button("RESTART")) {
			//		PhysXManager::GetInstance().RespawnVehicle();
			//		is_paused = false;
			//	}
			//	ImGui::End();
			//	ImGui::Render();
			//}
			//ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

		}
		return true;
	}

	// Getters
	GestionnaireDeTextures& GetTextureManager() { return texturesManager; }
	DIManipulateur& GetinputManager() { return inputManager; }
	TClasseDispositif* GetDispositif() { return pDispositif; }
	Planet* GetPlanet() { return pPlanet; }

protected:
	virtual ~Moteur() {
		Cleanup();
	};

	virtual int InitAnimation() {	
		TempsSuivant = GetTimeSpecific();
		TempsCompteurPrecedent = TempsSuivant;
		RenderScene(); // première Image
		return true;
	}

	virtual int InitScene() {
		if (!InitObjets()) return 1;

		// Ajustement du ratio par rapport à la taille de la fenêtre
		const float width = static_cast<float>(pDispositif->GetLargeur());
		const float height = static_cast<float>(pDispositif->GetHauteur());

		Vehicle* pVehicle = PhysXManager::GetInstance().GetVehicleObject();
		CameraManager::GetInstance().InitCameras(width, height, pVehicle->GetVehicle()->mPhysXState.physxActor.rigidBody);

		return 0;
	}

	bool InitObjets() {
		// =============== Skybox ===============
		// Création du mesh
		auto pSkybox = std::make_unique<Skybox>(20.0f, 20.0f, 20.0f, pDispositif);
		pSkybox->SetTexture(texturesManager.GetNewTexture2(L"Textures/skymap2.dds", pDispositif)); // RENOMMER GETNEWTEXTURE2

		// Création de l'objet DirectXMeshObject
		DirectXMeshObject* pObjectSkybox = new DirectXMeshObject(std::move(pSkybox), true);

		// ================================================================ VEHICULE MANAGER ============================================================================== //
		// Création du mesh
		ChargeurOBJ chargeurCar;
		chargeurCar.Chargement(ParametresChargement{ "car.obj", ".\\modeles\\" });

		std::unique_ptr<ObjetMesh> pCar = std::make_unique<ObjetMesh>(chargeurCar, pDispositif);
		pCar->UpdateMatScaling(XMMatrixScaling(2.0f, 2.0f, 2.0f));
		pCar->UpdateMatTranslation(XMMatrixTranslation(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z));

		// Création du Vehicle
		Vehicle* pVehicle = new Vehicle(std::move(pCar));
		
		//======================================================================= UI ==========================================================================
		// Création d’un objet sprite
		// Création de l’afficheur de sprites et ajout des sprites
		std::unique_ptr<AfficheurSprite> pAfficheurSprite =
			std::make_unique<AfficheurSprite>(pDispositif);
		/*pAfficheurSprite->AjouterSprite("Textures/Transparent.dds", 200, 400);
		pAfficheurSprite->AjouterSprite("Textures/uneTexture.dds", 500, 500, 100, 100);
		pAfficheurSprite->AjouterSprite("Textures/uneTexture.dds", 800, 200, 100, 100);*/
		AfficheurTexte::Init();
		const Gdiplus::FontFamily oFamily(L"Arial", nullptr);
		pPolice = std::make_unique<Gdiplus::Font>(&oFamily, 16.0f,
			Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
		/*auto pTexte2 = std::make_unique<AfficheurTexte>(pDispositif, 300, 100,
			pPolice.get(), XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0));
		pTexte2->Ecrire(L"test");
		pAfficheurSprite->AjouterSpriteTexte(pTexte2->GetTextureView(), 0, 200);
		auto pTexte3 = std::make_unique<AfficheurTexte>(pDispositif, 300, 100,
			pPolice.get(), XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0));
		pAfficheurSprite->AjouterSpriteTexte(pTexte3->GetTextureView(), 0, 100);*/
		UIManager::GetInstance().SetMesh(std::move(pAfficheurSprite));
		UIManager::GetInstance().SetFont(std::move(pPolice));
		std::function<void()> f_void = []() {};
		std::function<void()> f_pause = [&]() {
			is_paused = !is_paused;
			if (is_paused) Chronometer::GetInstance().Pause();
			else Chronometer::GetInstance().Resume();	};
		std::function<void()> f_restart = [&]() {
			PhysXManager::GetInstance().RespawnVehicle();
			is_paused = false; };
		const float width = static_cast<float>(pDispositif->GetLargeur());
		const float height = static_cast<float>(pDispositif->GetHauteur());
		UIManager::GetInstance().ChangeSize(width, height);
		UIManager::GetInstance().AddUIObject("chrono", XMINT2(0, 200), XMINT2(300, 100), 
			XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0), f_void);
		UIManager::GetInstance().AddUIObject("speed", XMINT2(0, 100), XMINT2(300, 100),
			XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0), f_void);
		UIManager::GetInstance().AddUIObject("pauseButton", XMINT2(width-20, 20), XMINT2(20, 20),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), f_pause);
		UIManager::GetInstance().UpdateUIObject("pauseButton", std::wstring(L"| |"));
		UIManager::GetInstance().AddUIObject("pauseMenu", XMINT2(width/2- 50, height/2), XMINT2(100, 20),
			XMINT4(255, 0, 0, 0), XMINT4(64, 0, 0, 0), f_void);
		UIManager::GetInstance().UpdateUIObject("pauseMenu", std::wstring(L"Pause"));
		UIManager::GetInstance().HideUIObject("pauseMenu");
		UIManager::GetInstance().AddUIObject("resumeButton", XMINT2(width / 2 - 150, height / 2 + 50), XMINT2(100, 30),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), f_pause);
		UIManager::GetInstance().UpdateUIObject("resumeButton", std::wstring(L"Resume"));
		UIManager::GetInstance().HideUIObject("resumeButton");
		UIManager::GetInstance().AddUIObject("restartButton", XMINT2(width / 2 + 50, height / 2 + 50), XMINT2(100, 30),
			XMINT4(255, 255, 255, 255), XMINT4(255, 0, 0, 0), f_restart);
		UIManager::GetInstance().UpdateUIObject("restartButton", std::wstring(L"Restart"));
		UIManager::GetInstance().HideUIObject("restartButton");
		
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
		inputManager.StatutClavier();
		inputManager.SaisirEtatSouris();
		return true;
	}

	bool AnimeScene(float tempsEcoule) {

		PhysXManager::GetInstance().AnimeScene(tempsEcoule);
		RenderManager::GetInstance().AnimeScene(tempsEcoule);

		return true;
	}

	virtual void Cleanup() {

		// Nettoyage ImGui
		ImGui_ImplDX11_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();

		if (pDispositif) { // Détruire le dispositif 
			delete pDispositif;
			pDispositif = nullptr;
		}

		PhysXManager::GetInstance().CleanupPhysics(true);
	}

	virtual bool RunSpecific() = 0; // Spécifiques - Doivent être implantés
	virtual int InitialisationsSpecific() = 0;
	virtual double GetTimeIntervalsInSec(int64_t start, int64_t stop) const = 0;
	virtual TClasseDispositif* CreationDispositifSpecific(const CDS_MODE cdsMode) = 0;
	virtual void BeginRenderSceneSpecific() = 0;
	virtual void EndRenderSceneSpecific() = 0;

};
} // namespace PM3D