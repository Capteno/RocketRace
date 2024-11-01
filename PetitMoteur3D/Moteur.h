#pragma once
#include "Singleton.h"
#include "Dispositif.h"

#include "Bloc.h" 
#include "CBlocEffet1.h"
#include "Skybox.h"
#include "Sphere.h"

#include "GestionnaireDeTextures.h" 
#include "CCamera.h" 
#include "CDIManipulateur.h" 
#include "HandleCameraWithKeyboard.h" 
#include "HandleCameraWithMouse.h" 
#include "Terrain.h"

#include "ObjectWithPhysxMesh.h"
#include "ObjectWithMesh.h"
#include "ObjectWithPhysx.h"

#include "PhysXData.h"
#include "PhysicsManager.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>

namespace PM3D
{
	constexpr int	 IMAGESPARSECONDE = 60;
	constexpr double EcartTemps = 1.0 / static_cast<double>(IMAGESPARSECONDE);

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

public: // A modifier surement 

	PhysXData pxData;

protected:
	// Variables pour le temps de l’animation 
	int64_t TempsSuivant = 0;
	int64_t TempsCompteurPrecedent = 0;
	virtual int64_t GetTimeSpecific() const = 0;

	std::vector<std::unique_ptr<CObjet3D>> ListeScene; // La seule scène
	std::vector<ObjectWithPhysxMesh*> gameObjects; // Les GameObjects présents dans la scene
	TClasseDispositif* pDispositif = nullptr; // Le dispositif de rendu 

	TClasseDispositif* GetDispositif() { return pDispositif; }

	CGestionnaireDeTextures TexturesManager; // Le gestionnaire de texture 

	CCamera freeCamera;
	CCamera levelCamera;
	ECameraType currentTypeCamera = FREE;
	CDIManipulateur GestionnaireDeSaisie; // Gestionnaire pour la saisie clavier
	HandleCameraWithKeyboard handleCameraKeyboard;
	HandleCameraWithMouse handleCameraMouse;

public:
	virtual void Run()
	{
		bool bBoucle = true;

		while (bBoucle)
		{
			// Propre à la plateforme - (Conditions d'arrêt, interface, messages)
			bBoucle = RunSpecific();

			// appeler la fonction d'animation
			if (bBoucle)
			{
				const int64_t TempsCompteurCourant = GetTimeSpecific();
				const double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

				handleCameraKeyboard.handleChangementCamera(GestionnaireDeSaisie, &currentTypeCamera);
				if (currentTypeCamera == FREE) { 
					handleCameraKeyboard.handleDeplacementFreeCamera(GestionnaireDeSaisie, &freeCamera, TempsEcoule);
					handleCameraKeyboard.handleRotationFreeCamera(GestionnaireDeSaisie, &freeCamera, TempsEcoule);
					handleCameraMouse.handleRotationFreeCamera(GestionnaireDeSaisie, &freeCamera);
				}
				else { handleCameraKeyboard.handleDeplacementLevelCamera(GestionnaireDeSaisie, &levelCamera, TempsEcoule); }

				bBoucle = Animation();
			}
		}
	}

	virtual int Initialisations()
	{
		PhysicsManager::InitPhysics(true, &pxData);

		// Propre à la plateforme
		InitialisationsSpecific();

		// * Initialisation du dispositif de rendu
		pDispositif = CreationDispositifSpecific(CDS_FENETRE);

		// * Initialisation de la scène 
		InitScene();

		// * Initialisation des paramètres de l'animation et 
		//   préparation de la première image
		InitAnimation();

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
	virtual bool Animation()
	{
		// méthode pour lire l’heure et calculer le 
		// temps écoulé 

		const int64_t TempsCompteurCourant = GetTimeSpecific();
		const double TempsEcoule =
			GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);
		// Est-il temps de rendre l’image ? 
		if (TempsEcoule > EcartTemps)
		{
			PhysicsManager::StepPhysics(true, &pxData, gameObjects); //On simule la physique
			// Affichage optimisé 
			pDispositif->Present();
			// On prépare la prochaine image 
			AnimeScene(TempsEcoule); 
			// On rend l’image sur la surface de travail 
			// (tampon d’arrière plan) 
			RenderScene();
			// Calcul du temps du prochain affichage 
			TempsCompteurPrecedent = TempsCompteurCourant;
		}
		return true;
	}

	// Getters
	CGestionnaireDeTextures& GetTextureManager() { return TexturesManager; }
	CDIManipulateur& GetGestionnaireDeSaisie() { return GestionnaireDeSaisie; }
	CCamera& GetFreeCamera() { return freeCamera; }
	CCamera& GetLevelCamera() { return levelCamera; }
	ECameraType GetTypeCurrentCamera() { return currentTypeCamera; }

protected:

	virtual ~CMoteur() {
		Cleanup();
	};

	virtual int InitAnimation()
	{	
		TempsSuivant = GetTimeSpecific();
		TempsCompteurPrecedent = TempsSuivant;
		// première Image
		RenderScene();
		return true;
	}

	virtual int InitScene()
	{
		if (!InitObjets()) return 1;

		//ajustement du ratio par rapport à la taille de la fenêtre

		const float largeur = static_cast<float>(pDispositif->GetLargeurClient());
		const float hauteur = static_cast<float>(pDispositif->GetHauteurClient());
		// Initialisation des caméras ( free & level )
		freeCamera.Init(XMVectorSet(0.0f, 0.0f, -100.0f, 1.0f),
						XMVectorSet(0.0f, 0.0f, 10.0f, 0.0f),
						XMVectorSet(0.0f, 1.0f, 0.0f, 1.0f), largeur, hauteur, FREE);
		levelCamera.Init(XMVectorSet(0.0f, 15.0f, 0.0f, 1.0f),
						XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f),
						XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f), largeur, hauteur, LEVEL);

		return 0;
	}

	bool InitObjets()
	{
		// =============== CBlocEffet1 ===============
		//std::unique_ptr<CBlocEffet1> pBloc = std::make_unique<CBlocEffet1>(2.0f, 2.0f, 2.0f, pDispositif);
		//pBloc->SetTexture(TexturesManager.GetNewTexture(L"UneTexture.dds", pDispositif));
		//ListeScene.push_back(std::move(pBloc));

		// =============== Skybox ===============
		//auto pSkybox = std::make_unique<CSkybox>(20.0f, 20.0f, 20.0f, pDispositif);
		//pSkybox->SetTexture(TexturesManager.GetNewTexture2(L"skymap.dds", pDispositif)); // true sert à rien c'est pour differencier les constructeur
		//ListeScene.push_back(std::move(pSkybox));
		
		// =============== Terrain ===============
		PxTransform const transformTerrain(PxVec3(0.0f, 0.0f, 0.0f));
		/*std::unique_ptr<CTerrain> pTerrain = std::make_unique<CTerrain>(pDispositif);
		pTerrain->SetTexture(TexturesManager.GetNewTexture(L"grass.dds", pDispositif),
			TexturesManager.GetNewTexture(L"snow.dds", pDispositif),
			TexturesManager.GetNewTexture(L"water2.dds", pDispositif));*/
		float sizeCubeTerrain = 1.0f;
		std::unique_ptr<CObjet3D> pTerrain = std::make_unique<CBlocEffet1>(sizeCubeTerrain, sizeCubeTerrain, sizeCubeTerrain, pDispositif);
		pTerrain->SetTexture(TexturesManager.GetNewTexture(L"grass.dds", pDispositif));
		pTerrain->Move(transformTerrain.p.x+ sizeCubeTerrain /2, transformTerrain.p.y+ sizeCubeTerrain / 2, transformTerrain.p.z+ sizeCubeTerrain / 2);
		PxRigidBody* pGravityCenter = pxData.pxPhysics->createRigidDynamic(transformTerrain);
		if (pGravityCenter) {
			pGravityCenter->setMass(50000);
			PxShape* pSphereShape = pxData.pxPhysics->createShape(PxBoxGeometry(PxVec3(sizeCubeTerrain, sizeCubeTerrain, sizeCubeTerrain)), *pxData.pxMaterial);
			if (pSphereShape) {
				pGravityCenter->attachShape(*pSphereShape);
				pSphereShape->release();
			}
			pxData.pxScene->addActor(*pGravityCenter);
		}
		ObjectWithPhysxMesh* terrainObject = new ObjectWithPhysxMesh(&pxData, std::move(pTerrain), pGravityCenter, pDispositif);
		pxData.gravityValue = 1.0f;
		pxData.gravityCenter = terrainObject;
		gameObjects.push_back(terrainObject);
		//ListeScene.push_back(std::move(pTerrain));

		// =============== Sphere ===============
		/*auto pSphere = std::make_unique<CSphere>(pDispositif);
		pSphere->SetTexture(TexturesManager.GetNewTexture(L"dirt.dds", pDispositif));
		ListeScene.push_back(std::move(pSphere));*/

		// ============== PhysX =================
		PxTransform const transform(PxVec3(0.0f, 10.0f, 100.0f));
		float sizeCube = 10.0f;
		std::unique_ptr<CObjet3D> meshCube = std::make_unique<CBlocEffet1>(sizeCube, sizeCube, sizeCube, pDispositif);
		meshCube->Move(transform.p.x + sizeCube / 2, transform.p.y + sizeCube / 2, transform.p.z + sizeCube / 2);
		//meshCube->Move(transform.p.x, transform.p.y, transform.p.z);

		PxRigidDynamic* pCube = pxData.pxPhysics->createRigidDynamic(transform);
		if (pCube) {
			PxShape* pCubeShape = pxData.pxPhysics->createShape(PxBoxGeometry(PxVec3(sizeCube, sizeCube, sizeCube)), *pxData.pxMaterial);
			if (pCubeShape) {
				pCube->attachShape(*pCubeShape);
				pCubeShape->release();
			}
			pxData.pxScene->addActor(*pCube);
		}
		ObjectWithPhysxMesh* pCubeTest = new ObjectWithPhysxMesh(&pxData, std::move(meshCube), pCube, pDispositif);
		//ListeScene.push_back(std::move(pCubeTest->mesh));
		gameObjects.push_back(pCubeTest);
		//ObjectWithPhysx* pCubeTest2 = new ObjectWithPhysx(10.0f, transform, pxPhysics, pxMaterial, pxScene);
		//ObjectWithMesh* pCubeTest3 = new ObjectWithMesh(10.0f, transform, pDispositif);
		//ListeScene.push_back(std::move(pCubeTest3->mesh));

		return true;
	}

	// Fonctions spécifiques au rendu et à la présentation de la scène 
	virtual bool RenderScene()
	{
		BeginRenderSceneSpecific();
		// Appeler les fonctions de dessin de chaque objet de la scène 
		for (auto& object3D : ListeScene)
		{
			object3D->Draw();
		}
		for (auto& gameObject : gameObjects)
		{
			gameObject->GetMesh()->Draw();
		}
		EndRenderSceneSpecific();
		return true;
	}

	bool AnimeScene(float tempsEcoule) {
		GestionnaireDeSaisie.StatutClavier();
		GestionnaireDeSaisie.SaisirEtatSouris();
		for (auto& gameObject : gameObjects)
		{
			gameObject->Update();
		}
		for (auto& object3D : ListeScene)
		{
			object3D->Anime(tempsEcoule);
		}
		return true;
	}

	virtual void Cleanup()
	{
		// détruire les objets 
		ListeScene.clear();

		// Détruire le dispositif 
		if (pDispositif)
		{
			delete pDispositif;
			pDispositif = nullptr;
		}

		PhysicsManager::CleanupPhysics(true, &pxData);
	}

	// Spécifiques - Doivent être implantés
	virtual bool RunSpecific() = 0;
	virtual int InitialisationsSpecific() = 0;
	virtual double GetTimeIntervalsInSec(int64_t start, int64_t stop) const = 0;
	virtual TClasseDispositif* CreationDispositifSpecific(const CDS_MODE cdsMode) = 0;
	virtual void BeginRenderSceneSpecific() = 0;
	virtual void EndRenderSceneSpecific() = 0;
};

} // namespace PM3D
