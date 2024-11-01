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

#include "ObjectWithMesh.h"
#include "ObjectWithPhysxMesh.h"
#include "ObjectWithPhysx.h"

#include "PxPhysicsAPI.h"
#include "../physx/snippets/snippetcommon/SnippetPrint.h"
#include "../physx/snippets/snippetcommon/SnippetPVD.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>

using namespace physx;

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
	inline static PxDefaultAllocator		pxAllocator;
	inline static PxDefaultErrorCallback	pxErrorCallback;
	inline static PxFoundation*				pxFoundation = NULL;
	inline static PxPhysics*				pxPhysics = NULL;
	inline static PxDefaultCpuDispatcher*	pxDispatcher = NULL;
	inline static PxScene*					pxScene = NULL;
	inline static PxMaterial*				pxMaterial = NULL;
	inline static PxPvd*					pxPvd = NULL;

protected:
	// Variables pour le temps de l’animation 
	int64_t TempsSuivant = 0;
	int64_t TempsCompteurPrecedent = 0;
	virtual int64_t GetTimeSpecific() const = 0;

	std::vector<std::unique_ptr<CObjet3D>> ListeScene; // La seule scène
	std::vector<ObjectWithPhysxMesh*> gameObjects; // Les GameObjects présnets dans la scene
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
		InitPhysics(true);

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

		StepPhysics(true); //On simule la physique
		const int64_t TempsCompteurCourant = GetTimeSpecific();
		const double TempsEcoule =
			GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);
		// Est-il temps de rendre l’image ? 
		if (TempsEcoule > EcartTemps)
		{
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
		auto pTerrain = std::make_unique<CTerrain>(pDispositif);
		pTerrain->SetTexture(TexturesManager.GetNewTexture(L"grass.dds", pDispositif),
			TexturesManager.GetNewTexture(L"snow.dds", pDispositif),
			TexturesManager.GetNewTexture(L"water2.dds", pDispositif));

		ListeScene.push_back(std::move(pTerrain));

		// =============== Sphere ===============
		/*auto pSphere = std::make_unique<CSphere>(pDispositif);
		pSphere->SetTexture(TexturesManager.GetNewTexture(L"dirt.dds", pDispositif));
		ListeScene.push_back(std::move(pSphere));*/

		// ============== PhysX =================
		PxTransform const transform(PxVec3(0.0f, 10.0f, 100.0f));
		ObjectWithPhysxMesh* pCubeTest = new ObjectWithPhysxMesh(10.0f, transform, pxPhysics, pxMaterial, pxScene, pDispositif);
		//ListeScene.push_back(std::move(pCubeTest->mesh));
		//pxScene->addActor(*pCubeTest->rigidBody);
		gameObjects.push_back(pCubeTest);
		//ObjectWithPhysx* pCubeTest2 = new ObjectWithPhysx(10.0f, transform, pxPhysics, pxMaterial, pxScene);
		//ObjectWithMesh* pCubeTest3 = new ObjectWithMesh(10.0f, transform, pDispositif);
		//ListeScene.push_back(std::move(pCubeTest3->mesh));

		return true;
	}

	void InitPhysics(bool interactive)
	{
		pxFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, pxAllocator, pxErrorCallback);

		pxPvd = PxCreatePvd(*pxFoundation);
		PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);
		pxPvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
		pxPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *pxFoundation, PxTolerancesScale(), true, pxPvd);

		PxSceneDesc sceneDesc(pxPhysics->getTolerancesScale());
		//sceneDesc.gravity = PxVec3(0.0f, -9.81f, 0.0f);
		//sceneDesc.gravity = PxVec3(0.0f, -0.1f, 0.0f);
		pxDispatcher = PxDefaultCpuDispatcherCreate(2);
		sceneDesc.cpuDispatcher = pxDispatcher;
		sceneDesc.filterShader = PxDefaultSimulationFilterShader;
		//sceneDesc.filterShader = CustomFilterShader;//PxDefaultSimulationFilterShader; 
		//sceneDesc.simulationEventCallback = myCallback;
		pxScene = pxPhysics->createScene(sceneDesc);

		PxPvdSceneClient* pvdClient = pxScene->getScenePvdClient();
		if (pvdClient)
		{
			pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
			pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
			pvdClient->setScenePvdFlag(PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
		}
		pxMaterial = pxPhysics->createMaterial(0.5f, 0.5f, 0.6f);
	}

	void StepPhysics(bool /*interactive*/)
	{
		pxScene->simulate(1.0f / 60.0f); // 60 FPS
		pxScene->fetchResults(true);

		const int n = pxScene->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC);
		PxActor** buffer = new PxActor * [n];
		pxScene->getActors(PxActorTypeFlag::eRIGID_DYNAMIC, buffer, n);
		for (int i = 0; i < n; i++) {
			PxRigidDynamic* rigidDynamic = (PxRigidDynamic*)buffer[i];
			rigidDynamic->addForce(PxVec3(0, 0, 1));
		}
	}

	void CleanupPhysics(bool /*interactive*/)
	{
		PX_RELEASE(pxScene);
		PX_RELEASE(pxDispatcher);
		PX_RELEASE(pxPhysics);
		if (pxPvd)
		{
			PxPvdTransport* transport = pxPvd->getTransport();
			PX_RELEASE(pxPvd);
			PX_RELEASE(transport);
		}
		PX_RELEASE(pxFoundation);

		printf("RocketRace done.\n");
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
			gameObject->mesh->Draw();
		}
		EndRenderSceneSpecific();
		return true;
	}

	bool AnimeScene(float tempsEcoule) {
		GestionnaireDeSaisie.StatutClavier();
		GestionnaireDeSaisie.SaisirEtatSouris();

		/*for (auto& object3D : ListeScene)
		{
			object3D->Anime(tempsEcoule);
		}*/
		const int n = pxScene->getNbActors(PxActorTypeFlag::eRIGID_DYNAMIC);
		PxActor** buffer = new PxActor *[n];
		pxScene->getActors(PxActorTypeFlag::eRIGID_DYNAMIC, buffer, n);
		PxRigidDynamic* rigidDynamic = (PxRigidDynamic*)buffer[0]; //A modifier pour relier l'index avec le gameobject  ===========================================
		for (auto& gameObject : gameObjects)
		{
			auto test1 = gameObject->rigidBody->getGlobalPose();
			auto test2 = rigidDynamic->getGlobalPose();
			gameObject->rigidBody->setGlobalPose(rigidDynamic->getGlobalPose());
			gameObject->Update();
		}
		delete [] buffer;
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

		CleanupPhysics(true);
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
