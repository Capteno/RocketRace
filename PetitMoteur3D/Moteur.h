#pragma once
#include "Singleton.h"
#include "Dispositif.h"

#include "CBlocEffet1.h"
#include "Skybox.h"
#include "Sphere.h"
#include "Terrain.h"

#include "GestionnaireDeTextures.h" 
#include "Camera.h" 
#include "VehiculeCamera.h" 
#include "CDIManipulateur.h" 
#include "CameraManager.h"

#include "ObjetMesh.h"
#include "ChargeurOBJ.h" 

#include "TypeObject.h"
#include "DynamicMeshObject.h"
#include "StaticMeshObject.h"
#include "StaticObject.h"
#include "DirectXMeshObject.h"
#include "Vehicle.h"

#include "PhysicsManager.h"
#include "RenderManager.h"

#include "Constantes.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>

namespace PM3D
{

//
//   TEMPLATE : CMoteur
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
template <class T, class TClasseDispositif> class CMoteur : public CSingleton<T>
{
public:
	// ... //

protected: 
	int64_t TempsSuivant = 0;							//
	int64_t TempsCompteurPrecedent = 0;					//	Variables pour le temps de l’animation 
	virtual int64_t GetTimeSpecific() const = 0;		//

	TClasseDispositif* pDispositif = nullptr;			// Le dispositif de rendu 
	CGestionnaireDeTextures texturesManager;			// Le gestionnaire de texture 
	CDIManipulateur inputManager;						// Le gestionnaire de saisie

private:
	PxRigidDynamic* pPhysXVehicule;

public:
	virtual void Run() {
		bool bBoucle = true;

		while (bBoucle) {
			bBoucle = RunSpecific(); // Propre à la plateforme - (Conditions d'arrêt, interface, messages)

			if (bBoucle) {
				const int64_t tempsCompteurCourant = GetTimeSpecific();
				const double tempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, tempsCompteurCourant);

				// ===================================================== TEST DEPLACEMENT VEHICULE =================================== //
				VehicleObject* pVehicle = PhysicsManager::GetInstance().GetVehicleObject();
				if (CameraManager::GetInstance().GetCurrentCameraType() != FREE && CameraManager::GetInstance().GetCurrentCameraType() != LEVEL) {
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
		PhysicsManager::GetInstance().InitPhysics(true);	// Initialisation de tout les paramètres de PhysX
		InitialisationsSpecific(); // Propre à la plateforme
		pDispositif = CreationDispositifSpecific(CDS_FENETRE); // Initialisation du dispositif de rendu
		InitScene(); // Initialisation de la scène 
		InitAnimation(); // Initialisation des paramètres de l'animation et préparation de la première image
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
			PhysicsManager::GetInstance().StepPhysics(true); // On simule la physique
			pDispositif->Present();	// Affichage optimisé 
			AnimeScene(TempsEcoule); // On prépare la prochaine image 
			RenderScene(); // On rend l’image sur la surface de travail (tampon d’arrière plan) 
			TempsCompteurPrecedent = TempsCompteurCourant; // Calcul du temps du prochain affichage
		}
		return true;
	}

	// Getters
	CGestionnaireDeTextures& GetTextureManager() { return texturesManager; }
	CDIManipulateur& GetinputManager() { return inputManager; }
	TClasseDispositif* GetDispositif() { return pDispositif; }

protected:
	virtual ~CMoteur() {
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

		VehicleObject* pVehicle = PhysicsManager::GetInstance().GetVehicleObject();
		CameraManager::GetInstance().InitCameras(width, height, pVehicle->GetVehicle()->mPhysXState.physxActor.rigidBody);

		return 0;
	}

	bool InitObjets() {
		// =============== Skybox ===============
		auto pSkybox = std::make_unique<CSkybox>(20.0f, 20.0f, 20.0f, pDispositif);
		pSkybox->SetTexture(texturesManager.GetNewTexture2(L"skymap2.dds", pDispositif)); // true sert à rien c'est pour differencier les constructeur
		DirectXMeshObject* pObjectSkybox = new DirectXMeshObject(std::move(pSkybox));

		//listeScene.push_back(std::move(pBloc));
		
		// =============== Terrain ===============

		/*std::unique_ptr<CTerrain> pTerrain = std::make_unique<CTerrain>(pDispositif);
		pTerrain->SetTexture(texturesManager.GetNewTexture(L"grass.dds", pDispositif),
			texturesManager.GetNewTexture(L"snow.dds", pDispositif),
			texturesManager.GetNewTexture(L"water2.dds", pDispositif));
		listeScene.push_back(std::move(pTerrain));*/

		// =============== Sphere ===============
		//std::unique_ptr<CObjet3D> pSphere = std::make_unique<CSphere>(pDispositif);
		//pSphere->SetTexture(texturesManager.GetNewTexture(L"dirt.dds", pDispositif));
		//DirectXMeshObject* pObjectSphere = new DirectXMeshObject(std::move(pSphere));

		// ============== PhysX =================
		const PxTransform transformMur(PxVec3(0.0f, 100.0f, 0.0f));
		const float xMur = 750.0f;
		const float yMur = 10.0f;
		const float zMur = 750.0f;

		// =========================================================== Centre de gravité ========================================================================= //

		// Création du mesh
		std::unique_ptr<CObjet3D> pMeshCentreGravite = std::make_unique<CBlocEffet1>(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, pDispositif);
		//pMeshCentreGravite->Move(transformCentreGravite.p.x, transformCentreGravite.p.y, transformCentreGravite.p.z);
		// Création de l'objet physx
		PxRigidDynamic* pPhysXGravityCenter = PhysicsManager::GetInstance().GetPhysics()->createRigidDynamic(TRANSFORM_PLANET);
		if (pPhysXGravityCenter) {
			pPhysXGravityCenter->setMass(MASS_GRAVITY_CENTER);
			PxShape* pShapeCentreGravite = PhysicsManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER)), *PhysicsManager::GetInstance().GetMaterial());
			if (pShapeCentreGravite) {
				PxFilterData gravityCenterFilterData;
				gravityCenterFilterData.word0 = STypeObject::eGravityCenter;
				pShapeCentreGravite->setSimulationFilterData(gravityCenterFilterData);
				pPhysXGravityCenter->attachShape(*pShapeCentreGravite);
				pShapeCentreGravite->release();
			}
			PhysicsManager::GetInstance().GetScene()->addActor(*pPhysXGravityCenter);
		}
		// Création du DynamicMeshObject
		DynamicMeshObject* pObjectCentreGravite = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter);		PhysicsManager::GetInstance().SetGravityCenter(pObjectCentreGravite);

		// ================================================================== Mur ================================================================================ //

		// Création du mesh
		std::unique_ptr<CObjet3D> pMeshMur = std::make_unique<CBlocEffet1>(xMur, yMur, zMur, pDispositif);
		pMeshMur->SetTexture(texturesManager.GetNewTexture(L"grass.dds", pDispositif));
		//pMeshMur->Move(transformMur.p.x, transformMur.p.y, transformMur.p.z);
		// Création de l'objet physx
		PxRigidStatic* pPhysXMur = PhysicsManager::GetInstance().GetPhysics()->createRigidStatic(transformMur);
		PxShape* pShapeMur = PhysicsManager::GetInstance().GetPhysics()->createShape(PxBoxGeometry(PxVec3(xMur, yMur, zMur)), *PhysicsManager::GetInstance().GetMaterial());
		if (pShapeMur) {
			PxFilterData planetFilterData;
			planetFilterData.word0 = STypeObject::ePlanet;
			pShapeMur->setSimulationFilterData(planetFilterData);
			pPhysXMur->attachShape(*pShapeMur);
			pShapeMur->release();
		}
		//PhysicsManager::GetInstance().GetScene()->addActor(*pPhysXMur);
		// Création du StaticMeshObject
		//StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshMur), pPhysXMur);

		// ================================================================== Planet ================================================================================ //

		PxRigidStatic* pPlanet = PhysicsManager::GetInstance().GetPhysics()->createRigidStatic(TRANSFORM_PLANET);
		PxShape* pShapePlanet = PhysicsManager::GetInstance().GetPhysics()->createShape(PxSphereGeometry(RADIUS_PLANET), * PhysicsManager::GetInstance().GetMaterial());
		if (pShapePlanet) {
			PxFilterData planetFilterData;
			planetFilterData.word0 = STypeObject::ePlanet;
			pShapePlanet->setSimulationFilterData(planetFilterData);
			pPlanet->attachShape(*pShapePlanet);
			pShapePlanet->release();
		}
		PhysicsManager::GetInstance().GetScene()->addActor(*pPlanet);
		StaticMeshObject* pObjectPlanet = new StaticMeshObject(std::move(pSphere), pPlanet);

		// ================================================================ VEHICULE ============================================================================== //

		std::unique_ptr<CBlocEffet1> pMeshVehicule = std::make_unique<CBlocEffet1>(SIZE_X_VEHICLE, SIZE_Y_VEHICLE, SIZE_Z_VEHICLE, pDispositif);
		pMeshVehicule->SetTexture(texturesManager.GetNewTexture(L"water2.dds", pDispositif));
		pMeshVehicule->Move(TRANSFORM_VEHICLE.p.x, TRANSFORM_VEHICLE.p.y, TRANSFORM_VEHICLE.p.z);

		VehicleObject* pVehicle = new VehicleObject(std::move(pMeshVehicule));

		// ================================================================ TEST ============================================================================== //

		CParametresChargement param = CParametresChargement{};
		//param.NomFichier = ".\\modeles\\jin\\jin.obj";
		param.NomFichier = ".\\modeles\\boule2.obj";
		//param.NomFichier = ".\\modeles\\PoliceCar\\Police car.obj";
		param.NomChemin = "";
		param.bInverserCulling = false;
		param.bMainGauche = false;


		// Constructeur avec format binaire
		CChargeurOBJ chargeur;
		chargeur.Chargement(param);

		//CObjetMesh* pMesh = new CObjetMesh()
		std::unique_ptr<CObjetMesh> pVoit = std::make_unique<CObjetMesh>(chargeur, pDispositif);
		// Puis, il est ajouté à la scène
		DirectXMeshObject* pObjectVoit = new DirectXMeshObject(std::move(pVoit));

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

		PhysicsManager::GetInstance().AnimeScene(tempsEcoule);
		RenderManager::GetInstance().AnimeScene(tempsEcoule);

		return true;
	}

	virtual void Cleanup() {
		
		//listeScene.clear(); // Détruire les objets 

		if (pDispositif) { // Détruire le dispositif 
			delete pDispositif;
			pDispositif = nullptr;
		}
		PhysicsManager::GetInstance().CleanupPhysics(true);
	}

	virtual bool RunSpecific() = 0; // Spécifiques - Doivent être implantés
	virtual int InitialisationsSpecific() = 0;
	virtual double GetTimeIntervalsInSec(int64_t start, int64_t stop) const = 0;
	virtual TClasseDispositif* CreationDispositifSpecific(const CDS_MODE cdsMode) = 0;
	virtual void BeginRenderSceneSpecific() = 0;
	virtual void EndRenderSceneSpecific() = 0;

private:
	// ... //
};
} // namespace PM3D