#pragma once
#include "Singleton.h"
#include "Dispositif.h"

#include "Bloc.h"
#include "Skybox.h"
#include "Sphere.h"
#include "Terrain.h"

#include "GestionnaireDeTextures.h" 
#include "Camera.h" 
#include "VehiculeCamera.h" 
#include "CameraManager.h"

#include "DIManipulateur.h" 

#include "ChargeurOBJ.h" 

#include "TypeObject.h"
#include "ObjetMesh.h"
#include "DynamicMeshObject.h"
#include "StaticMeshObject.h"
#include "DirectXMeshObject.h"
#include "Vehicle.h"

#include "PhysXManager.h"
#include "RenderManager.h"

#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

#include "Constantes.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>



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

private:
	// ... //
	float test = 100.0f;

public:
	virtual void Run() {
		bool bBoucle = true;

		while (bBoucle) {
			bBoucle = RunSpecific(); // Propre à la plateforme - (Conditions d'arrêt, interface, messages)

			if (bBoucle) {
				const int64_t tempsCompteurCourant = GetTimeSpecific();
				const double tempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, tempsCompteurCourant);

				// Début du frame ImGui
				ImGui_ImplDX11_NewFrame();
				ImGui_ImplWin32_NewFrame();
				ImGui::NewFrame();

				ImGui::SliderFloat("X Vehicule", &test, 5.0f, 200.0f);
				ImGui::Text("X Vehicule : %.2f", SIZE_X_VEHICLE);

				//ImGui::ShowDemoWindow();

				ImGui::Render();
				ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

				// ===================================================== TEST DEPLACEMENT VEHICULE =================================== //
				Vehicle* pVehicle = PhysXManager::GetInstance().GetVehicleObject();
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
				bBoucle = Animation();
				CameraManager::GetInstance().HandleCameras(inputManager, tempsEcoule);
			}
		}
	}

	virtual int Initialisations() {
		PhysXManager::GetInstance().InitPhysics(true);	// Initialisation de tout les paramètres de PhysX
		InitialisationsSpecific(); // Propre à la plateforme
		pDispositif = CreationDispositifSpecific(CDS_FENETRE); // Initialisation du dispositif de rendu

		InitScene(); // Initialisation de la scène 
		InitAnimation(); // Initialisation des paramètres de l'animation et préparation de la première image

		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		ImGui_ImplWin32_Init(MoteurWindows::GetInstance().GetHWND()); // Utilisation de la fenêtre du moteur
		ImGui_ImplDX11_Init(GetDispositif()->GetD3DDevice(), GetDispositif()->GetImmediateContext());
		ImGui::StyleColorsDark(); // Changer le style pour un thème sombre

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
		 
		if (TempsEcoule > ECART_TEMPS) {	// Est-il temps de rendre l’image ?
			PhysXManager::GetInstance().StepPhysics(true); // On simule la physique
			pDispositif->Present();	// Affichage optimisé 
			AnimeScene(TempsEcoule); // On prépare la prochaine image 
			RenderScene(); // On rend l’image sur la surface de travail (tampon d’arrière plan) 
			TempsCompteurPrecedent = TempsCompteurCourant; // Calcul du temps du prochain affichage
		}
		return true;
	}

	// Getters
	GestionnaireDeTextures& GetTextureManager() { return texturesManager; }
	DIManipulateur& GetinputManager() { return inputManager; }
	TClasseDispositif* GetDispositif() { return pDispositif; }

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
		const float width = static_cast<float>(pDispositif->GetLargeurClient());
		const float height = static_cast<float>(pDispositif->GetHauteurClient());

		Vehicle* pVehicle = PhysXManager::GetInstance().GetVehicleObject();
		CameraManager::GetInstance().InitCameras(width, height, pVehicle->GetVehicle()->mPhysXState.physxActor.rigidBody);

		return 0;
	}

	bool InitObjets() {
		// =============== Skybox ===============
		auto pSkybox = std::make_unique<Skybox>(20.0f, 20.0f, 20.0f, pDispositif);
		pSkybox->SetTexture(texturesManager.GetNewTexture2(L"Textures/skymap2.dds", pDispositif)); // true sert à rien c'est pour differencier les constructeur
		DirectXMeshObject* pObjectSkybox = new DirectXMeshObject(std::move(pSkybox));

		//listeScene.push_back(std::move(pBloc));
		
		// =============== Terrain ===============

		/*std::unique_ptr<CTerrain> pTerrain = std::make_unique<CTerrain>(pDispositif);
		pTerrain->SetTexture(texturesManager.GetNewTexture(L"grass.dds", pDispositif),
			texturesManager.GetNewTexture(L"snow.dds", pDispositif),
			texturesManager.GetNewTexture(L"water2.dds", pDispositif));
		listeScene.push_back(std::move(pTerrain));*/

		// ============== PhysX =================
		const PxTransform transformMur(PxVec3(0.0f, -515.0f, 50.0f));
		const float xMur = 15.0f;
		const float yMur = 25.0f;
		const float zMur = 3.0f;

		// =========================================================== Centre de gravité ========================================================================= //

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshCentreGravite = std::make_unique<Bloc>(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, pDispositif);
		//pMeshCentreGravite->Move(transformCentreGravite.p.x, transformCentreGravite.p.y, transformCentreGravite.p.z);
		// Création de l'objet physx
		PxRigidDynamic* pPhysXGravityCenter = PhysXManager::GetInstance().GetPhysics()->createRigidDynamic(INIT_TRANSFORM_PLANET);
		if (pPhysXGravityCenter) {
			pPhysXGravityCenter->setMass(MASS_GRAVITY_CENTER);
			PxShape* pShapeCentreGravite = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER)), *PhysXManager::GetInstance().GetMaterial());
			if (pShapeCentreGravite) {
				PxFilterData gravityCenterFilterData;
				gravityCenterFilterData.word0 = STypeObject::eGravityCenter;
				pShapeCentreGravite->setSimulationFilterData(gravityCenterFilterData);
				pPhysXGravityCenter->attachShape(*pShapeCentreGravite);
				pShapeCentreGravite->release();
			}
			PhysXManager::GetInstance().GetScene()->addActor(*pPhysXGravityCenter);
		}
		// Création du DynamicMeshObject
		DynamicMeshObject* pObjectCentreGravite = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter);		PhysXManager::GetInstance().SetGravityCenter(pObjectCentreGravite);

		// ================================================================== Mur ================================================================================ //

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Bloc>(xMur, yMur, zMur, pDispositif);
		pMeshMur->SetTexture(texturesManager.GetNewTexture(L"Textures/Lignearrivee.dds", pDispositif));
		//pMeshMur->Move(transformMur.p.x, transformMur.p.y, transformMur.p.z);
		// Création de l'objet physx
		PxRigidStatic* pPhysXMur = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transformMur);
		PxShape* pShapeMur = PhysXManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(xMur, yMur, zMur)), *PhysXManager::GetInstance().GetMaterial());
		if (pShapeMur) {
			PxFilterData planetFilterData;
			planetFilterData.word0 = STypeObject::eRespawnCollader;
			pShapeMur->setSimulationFilterData(planetFilterData);
			pPhysXMur->attachShape(*pShapeMur);
			pShapeMur->release();
		}
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXMur);
		// Création du StaticMeshObject
		StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshMur), pPhysXMur);

		// ================================================================== Planet ================================================================================ //

		PxRigidStatic* pPlanet = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(INIT_TRANSFORM_PLANET);
		PxShape* pShapePlanet = PhysXManager::GetInstance().GetPhysics()->createShape(PxSphereGeometry(RADIUS_PLANET), * PhysXManager::GetInstance().GetMaterial());
		if (pShapePlanet) {
			PxFilterData planetFilterData;
			planetFilterData.word0 = STypeObject::ePlanet;
			pShapePlanet->setSimulationFilterData(planetFilterData);
			pPlanet->attachShape(*pShapePlanet);
			pShapePlanet->release();
		}
		PhysXManager::GetInstance().GetScene()->addActor(*pPlanet);

		ParametresChargement param = ParametresChargement{};
		//param.NomFichier = ".\\modeles\\jin\\jin.obj";
		param.NomFichier = "boule.obj";
		//param.NomFichier = ".\\modeles\\PoliceCar\\Police car.obj";
		param.NomChemin = ".\\modeles\\";
		param.bInverserCulling = true;
		param.bMainGauche = false;


		// Constructeur avec format binaire
		ChargeurOBJ chargeur;
		chargeur.Chargement(param);

		//CObjetMesh* pMesh = new CObjetMesh()
		std::unique_ptr<ObjetMesh> pVoit = std::make_unique<ObjetMesh>(chargeur, pDispositif);
		

		StaticMeshObject* pObjectPlanet = new StaticMeshObject(std::move(pVoit), pPlanet);

		// ================================================================ VEHICULE ============================================================================== //

		std::unique_ptr<Bloc> pMeshVehicule = std::make_unique<Bloc>(SIZE_X_VEHICLE, SIZE_Y_VEHICLE, SIZE_Z_VEHICLE, pDispositif);
		pMeshVehicule->SetTexture(texturesManager.GetNewTexture(L"Textures/water2.dds", pDispositif));
		pMeshVehicule->Move(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z);

		Vehicle* pVehicle = new Vehicle(std::move(pMeshVehicule));

		return true;
	}

	// Fonctions spécifiques au rendu et à la présentation de la scène 
	virtual bool RenderScene() {
		BeginRenderSceneSpecific();

		RenderManager::GetInstance().RenderScene();

		EndRenderSceneSpecific();
		return true;
	}

	bool AnimeScene(float tempsEcoule) {
		inputManager.StatutClavier();
		inputManager.SaisirEtatSouris();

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