#pragma once
#include "Singleton.h"
#include "Dispositif.h"

#include "Bloc.h" 
#include "CBlocEffet1.h"
#include "Skybox.h"
#include "Sphere.h"
#include "Terrain.h"

#include "GestionnaireDeTextures.h" 
#include "Camera.h" 
#include "VehiculeCamera.h" 
#include "CDIManipulateur.h" 
#include "CameraManager.h"
#include "PhysicsManager.h"

#include "DynamicObject.h"
#include "MeshObject.h"
#include "DynamicMeshObject.h"
#include "StaticMeshObject.h"
#include "StaticObject.h"

#include "Constantes.h"
#include "PhysXData.h"
#include "CameraData.h"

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

	std::vector<std::unique_ptr<CObjet3D>> listeScene;	// La seule scène
	std::vector<DynamicMeshObject*> gameObjects_DMP;	// Les gameObjects dynamic présents dans la scene avec une physique et un mesh
	std::vector<StaticMeshObject*> gameObjects_SMP;		// Les gameObjects static présents dans la scene avec une physique et un mesh
	std::vector<DynamicObject*> gameObjects_DP;			// Les gameObjects dynamic présents dans la scene avec uniquement une physique
	std::vector<StaticObject*> gameObjects_SP;			// Les gameObjects static présents dans la scene avec uniquement une physique
	std::vector<MeshObject*> gameObjects_M;				// Les gameObjects présents dans la scene avec uniquement un mesh

	TClasseDispositif* pDispositif = nullptr;			// Le dispositif de rendu 

	CGestionnaireDeTextures texturesManager;			// Le gestionnaire de texture 
	CDIManipulateur inputManager;						// Le gestionnaire de saisie

private:
	SPhysXData pxData;
	SCameraData cameraData;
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
				if (cameraData.currentTypeCamera != FREE && cameraData.currentTypeCamera != LEVEL) {
					if (inputManager.ToucheAppuyee(DIK_SPACE)) {
						pPhysXVehicule->addForce(PxVec3(0.0f, 0.1f, 0.0f));
					}
					if ((inputManager.ToucheAppuyee(DIK_W) || inputManager.ToucheAppuyee(DIK_Z))) {
						//pPhysXVehicule->addForce(PxVec3(0.0f, 0.0f, 0.5f));
						PxTransform newPose = pPhysXVehicule->getGlobalPose();
						newPose.p += PxVec3(0.0f, 0.0f, 0.005f);
						pPhysXVehicule->setGlobalPose(newPose);
					}
					if (inputManager.ToucheAppuyee(DIK_S)) {
						//pPhysXVehicule->addForce(PxVec3(0.0f, 0.0f, -0.5f));
						PxTransform newPose = pPhysXVehicule->getGlobalPose();
						newPose.p += PxVec3(0.0f, 0.0f, -0.005f);
						pPhysXVehicule->setGlobalPose(newPose);
					}
					if (inputManager.ToucheAppuyee(DIK_A) || inputManager.ToucheAppuyee(DIK_Q)) {
						//pPhysXVehicule->addForce(PxVec3(0.5f, 0.0f, 0.0f));
						PxTransform newPose = pPhysXVehicule->getGlobalPose();
						newPose.p += PxVec3(0.005f, 0.0f, 0.0f);
						pPhysXVehicule->setGlobalPose(newPose);
					}
					if (inputManager.ToucheAppuyee(DIK_D)) {
						//pPhysXVehicule->addForce(PxVec3(-0.5f, 0.0f, 0.0f));
						PxTransform newPose = pPhysXVehicule->getGlobalPose();
						newPose.p += PxVec3(-0.005f, 0.0f, 0.0f);
						pPhysXVehicule->setGlobalPose(newPose);
					}
				}
				bBoucle = Animation();
				CameraManager::HandleCameras(inputManager, &cameraData, tempsEcoule);
			}
		}
	}

	virtual int Initialisations() {
		PhysicsManager::InitPhysics(true, &pxData);	// Initialisation de tout les paramètres de PhysX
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
			PhysicsManager::StepPhysics(true, &pxData, gameObjects_DMP); // On simule la physique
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
	Camera* GetFreeCamera() { return cameraData.pFreeCamera; }
	Camera* GetLevelCamera() { return cameraData.pLevelCamera; }
	Camera* GetFirstPersonCamera() { return cameraData.pFirstPersonCamera; }
	Camera* GetThirdPersonCamera() { return cameraData.pThirdPersonCamera; }
	Camera* GetBackCamera() { return cameraData.pBackCamera; }
	ECameraType GetTypeCurrentCamera() { return cameraData.currentTypeCamera; }
	XMMATRIX GetCurrentMatViewProj() {
		switch (cameraData.currentTypeCamera) {
		case FREE:
			return cameraData.pFreeCamera->GetMatViewProj();
		case LEVEL:
			return cameraData.pLevelCamera->GetMatViewProj();
		case FIRST_PERSON:
			return cameraData.pFirstPersonCamera->GetMatViewProj();
		case THIRD_PERSON:
			return cameraData.pThirdPersonCamera->GetMatViewProj();
		case BACK:
			return cameraData.pBackCamera->GetMatViewProj();
		default:
			return XMMatrixIdentity();
		}
	}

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

		CameraManager::InitCameras(&cameraData, width, height, pPhysXVehicule);

		return 0;
	}

	bool InitObjets() {
		// =============== Skybox ===============
		auto pSkybox = std::make_unique<CSkybox>(20.0f, 20.0f, 20.0f, pDispositif);
		pSkybox->SetTexture(texturesManager.GetNewTexture2(L"skymap2.dds", pDispositif)); // true sert à rien c'est pour differencier les constructeur
		listeScene.push_back(std::move(pSkybox));

		// =============== CBlocEffet1 ===============
		//std::unique_ptr<CBlocEffet1> pBloc = std::make_unique<CBlocEffet1>(2.0f, 2.0f, 2.0f, pDispositif);
		//pBloc->SetTexture(texturesManager.GetNewTexture(L"UneTexture.dds", pDispositif));
		//listeScene.push_back(std::move(pBloc));
		
		// =============== Terrain ===============

		/*std::unique_ptr<CTerrain> pTerrain = std::make_unique<CTerrain>(pDispositif);
		pTerrain->SetTexture(texturesManager.GetNewTexture(L"grass.dds", pDispositif),
			texturesManager.GetNewTexture(L"snow.dds", pDispositif),
			texturesManager.GetNewTexture(L"water2.dds", pDispositif));
		listeScene.push_back(std::move(pTerrain));*/

		// =============== Sphere ===============
		/*auto pSphere = std::make_unique<CSphere>(pDispositif);
		pSphere->SetTexture(texturesManager.GetNewTexture(L"dirt.dds", pDispositif));
		listeScene.push_back(std::move(pSphere));*/

		// ============== PhysX =================
		const PxTransform transformCentreGravite(PxVec3(0.0f, -1000.0f, 0.0f));
		const PxTransform transformMur(PxVec3(0.0f, 100.0f, 0.0f));
		const PxTransform transformVehicule(PxVec3(0.0f, 116.0f, 0.0f));
		const int massCentreGravite = 50000;
		const float sizeCentreGravite = 10.0f;
		const float xMur = 1000.0f;
		const float yMur = 5.0f;
		const float zMur = 1000.0f;
		const float xVehicule = 10.0f;
		const float yVehicule = 10.0f;
		const float zVehicule = 10.0f;

		// =========================================================== Centre de gravité ========================================================================= //

		// Création du mesh
		std::unique_ptr<CObjet3D> pMeshCentreGravite = std::make_unique<CBlocEffet1>(sizeCentreGravite, sizeCentreGravite, sizeCentreGravite, pDispositif);
		//pMeshCentreGravite->Move(transformCentreGravite.p.x, transformCentreGravite.p.y, transformCentreGravite.p.z);
		// Création de l'objet physx
		PxRigidDynamic* pPhysXGravityCenter = pxData.pxPhysics->createRigidDynamic(transformCentreGravite);
		if (pPhysXGravityCenter) {
			pPhysXGravityCenter->setMass(massCentreGravite);
			PxShape* pShapeCentreGravite = pxData.pxPhysics->createShape(PxBoxGeometry(PxVec3(sizeCentreGravite, sizeCentreGravite, sizeCentreGravite)), *pxData.pxMaterial);
			if (pShapeCentreGravite) {
				pPhysXGravityCenter->attachShape(*pShapeCentreGravite);
				pShapeCentreGravite->release();
			}
			pxData.pxScene->addActor(*pPhysXGravityCenter);
		}
		// Création du DynamicMeshObject
		DynamicMeshObject* pObjectCentreGravite = new DynamicMeshObject(std::move(pMeshCentreGravite), pPhysXGravityCenter);
		pxData.gravityValue = 1.0f;
		pxData.gravityCenter = pObjectCentreGravite;
		gameObjects_DMP.push_back(pObjectCentreGravite);

		// ================================================================== Mur ================================================================================ //

		// Création du mesh
		std::unique_ptr<CObjet3D> pMeshMur = std::make_unique<CBlocEffet1>(xMur, yMur, zMur, pDispositif);
		pMeshMur->SetTexture(texturesManager.GetNewTexture(L"grass.dds", pDispositif));
		//pMeshMur->Move(transformMur.p.x, transformMur.p.y, transformMur.p.z);
		// Création de l'objet physx
		PxRigidStatic* pPhysXMur = pxData.pxPhysics->createRigidStatic(transformMur);
		PxShape* pShapeMur = pxData.pxPhysics->createShape(PxBoxGeometry(PxVec3(xMur, yMur, zMur)), *pxData.pxMaterial);
		if (pShapeMur) {
			pPhysXMur->attachShape(*pShapeMur);
			pShapeMur->release();
		}
		pxData.pxScene->addActor(*pPhysXMur);
		// Création du StaticMeshObject
		StaticMeshObject* pObjectMur = new StaticMeshObject(std::move(pMeshMur), pPhysXMur);
		gameObjects_SMP.push_back(pObjectMur);

		// ================================================================ VEHICULE ============================================================================== //

		// Création du mesh
		std::unique_ptr<CObjet3D> pMeshVehicule = std::make_unique<CBlocEffet1>(xVehicule, yVehicule, zVehicule, pDispositif);
		pMeshVehicule->SetTexture(texturesManager.GetNewTexture(L"water2.dds", pDispositif));
		//pMeshVehicule->Move(transformVehicule.p.x, transformVehicule.p.y, transformVehicule.p.z);
		// Création de l'objet physx
		pPhysXVehicule = pxData.pxPhysics->createRigidDynamic(transformVehicule);
		if (pPhysXVehicule) {
			//pPhysXVehicule->setMass(100);
			PxShape* pShapeVehicule = pxData.pxPhysics->createShape(PxBoxGeometry(PxVec3(xVehicule, yVehicule, zVehicule)), *pxData.pxMaterial);
			if (pShapeVehicule) {
				pPhysXVehicule->attachShape(*pShapeVehicule);
				pShapeVehicule->release();
			}
			pxData.pxScene->addActor(*pPhysXVehicule);
		}
		// Création du DynamicMeshObject
		DynamicMeshObject* pObjectVehicule = new DynamicMeshObject(std::move(pMeshVehicule), pPhysXVehicule);
		gameObjects_DMP.push_back(pObjectVehicule);

		return true;
	}

	// Fonctions spécifiques au rendu et à la présentation de la scène 
	virtual bool RenderScene() {
		BeginRenderSceneSpecific();

		// Appeler les fonctions de dessin de chaque objet de la scène 
		for (auto& object3D : listeScene) {
			object3D->Draw();
		}

		// Appeler les fonctions de dessin de chaque game object ayant une physique et une mesh (dynamic)
		for (auto& gameObject : gameObjects_DMP) {
			gameObject->GetMesh()->Draw();
		}

		// Appeler les fonctions de dessin de chaque game object ayant une physique et une mesh (static)
		for (auto& gameObject : gameObjects_SMP) {
			gameObject->GetMesh()->Draw();
		}

		// Appeler les fonctions de dessin de chaque game object ayant uniquement une mesh
		for (auto& gameObject : gameObjects_M) {
			gameObject->GetMesh()->Draw();
		}

		EndRenderSceneSpecific();
		return true;
	}

	bool AnimeScene(float tempsEcoule) {
		inputManager.StatutClavier();
		inputManager.SaisirEtatSouris();

		for (auto& gameObject : gameObjects_DMP) {
			gameObject->Update();
		}
		for (auto& object3D : listeScene) {
			object3D->Anime(tempsEcoule);
		}
		return true;
	}

	virtual void Cleanup() {
		
		listeScene.clear(); // Détruire les objets 

		if (pDispositif) { // Détruire le dispositif 
			delete pDispositif;
			pDispositif = nullptr;
		}
		PhysicsManager::CleanupPhysics(true, &pxData);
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