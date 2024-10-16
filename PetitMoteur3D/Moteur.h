#pragma once
#include "Singleton.h"
#include "Dispositif.h"
#include "Objet3D.h" 
#include "Bloc.h" 
#include "CBlocEffet1.h"
#include "GestionnaireDeTextures.h" 
#include "CCamera.h" 
#include "CDIManipulateur.h" 
#include "Terrain.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <memory>

namespace PM3D
{
	constexpr int IMAGESPARSECONDE = 60;
	constexpr double EcartTemps = 1.0 / static_cast<double>(IMAGESPARSECONDE);
	enum ECameraType {
		FREE,
		LEVEL
	};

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
				static bool isCKeyPreviouslyPressed = false;

				if (GestionnaireDeSaisie.ToucheAppuyee(DIK_C)) {
					if (!isCKeyPreviouslyPressed) {
						if (currentTypeCamera == FREE) {
							currentTypeCamera = LEVEL;
						}
						else {
							currentTypeCamera = FREE;
						}
						isCKeyPreviouslyPressed = true;
					}
				}
				else {
					isCKeyPreviouslyPressed = false;
				}
				if (currentTypeCamera == FREE) {
					const int64_t TempsCompteurCourant = GetTimeSpecific();
					const float cameraSpeed = 0.001f;//0.00001f;
					const float directionYMax = 1.0f;
					const float directionYMin = -directionYMax;
					double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_UP))
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVector3Normalize(freeCamera.GetDirection()) * cameraSpeed * TempsEcoule); // XMVectorSet(0.0f, 0.0f, cameraSpeed, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LEFT))
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVectorSet(-cameraSpeed * TempsEcoule, 0.0f, 0.0f, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_RIGHT))
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVectorSet(cameraSpeed * TempsEcoule, 0.0f, 0.0f, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_DOWN))
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVector3Normalize(freeCamera.GetDirection()) * -cameraSpeed * TempsEcoule);//XMVectorSet(0.0f, 0.0f, -cameraSpeed, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_A) || GestionnaireDeSaisie.ToucheAppuyee(DIK_Q))
					{
						freeCamera.Rotate(TempsEcoule, -cameraSpeed, 0.0f);
						//camera.SetDirection(XMVector3Normalize(camera.GetDirection() + XMVector3Normalize(XMVectorSet(-cameraSpeed * TempsEcoule, 0.0f, 0.0f, 0.0f))));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_D))
					{
						freeCamera.Rotate(TempsEcoule, cameraSpeed, 0.0f);
						//camera.SetDirection(XMVector3Normalize(camera.GetDirection() + XMVector3Normalize(XMVectorSet(cameraSpeed * TempsEcoule, 0.0f, 0.0f, 0.0f))));
					}
					if ((GestionnaireDeSaisie.ToucheAppuyee(DIK_W) || GestionnaireDeSaisie.ToucheAppuyee(DIK_Z)) && XMVectorGetY(freeCamera.GetDirection()) < directionYMax)
					{
						freeCamera.Rotate(TempsEcoule, 0.0f, -cameraSpeed);
						//camera.SetDirection(XMVector3Normalize(camera.GetDirection() + XMVectorSet(0.0f, cameraSpeed * TempsEcoule, 0.0f, 0.0f)));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_S) && XMVectorGetY(freeCamera.GetDirection()) > directionYMin)
					{
						freeCamera.Rotate(TempsEcoule, 0.0f, cameraSpeed);
						//camera.SetDirection(XMVector3Normalize(camera.GetDirection() + XMVectorSet(0.0f, -cameraSpeed * TempsEcoule, 0.0f, 0.0f)));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LSHIFT))
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVectorSet(0.0f, cameraSpeed * TempsEcoule, 0.0f, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LCONTROL))
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVectorSet(0.0f, -cameraSpeed * TempsEcoule, 0.0f, 0.0f));
					}
					freeCamera.Update();
				}
				bBoucle = Animation();
			}
		}
	}

	virtual int Initialisations()
	{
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

	//const XMMATRIX& GetMatView() const { return m_MatView; }
	//const XMMATRIX& GetMatProj() const { return m_MatProj; }
	//const XMMATRIX& GetMatViewProj() const { return m_MatViewProj; }

	CGestionnaireDeTextures& GetTextureManager() { return TexturesManager; }

	CDIManipulateur& GetGestionnaireDeSaisie() { return GestionnaireDeSaisie; }
	CCamera& GetFreeCamera() { return freeCamera; }
	CCamera& GetLevelCamera() { return levelCamera; }
	ECameraType GetTypeCurrentCamera() { return currentTypeCamera; }

protected:

	// Variables pour le temps de l’animation 
	int64_t TempsSuivant = 0;
	int64_t TempsCompteurPrecedent = 0;
	virtual int64_t GetTimeSpecific() const = 0;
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

		freeCamera.Init(XMVectorSet(0.0f, 0.0f, -10.0f, 1.0f),
						XMVectorSet(0.0f, 0.0f, 10.0f, 0.0f),
						XMVectorSet(0.0f, 1.0f, 0.0f, 1.0f));
		levelCamera.Init(XMVectorSet(0.0f, 35.0f, 0.0f, 1.0f),
						XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f),
						XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f));
		freeCamera.Update();
		levelCamera.Update();
		return 0;
	}

	bool InitObjets()
	{
		//CBlocEffet1* pBloc;
		//// Création d’un cube de 2 X 2 X 2 unités 
		//// Le bloc est créé dans notre programme et sur le dispositif 
		//pBloc = new CBlocEffet1(2, 2, 2, pDispositif);
		//// Lui assigner une texture 
		//pBloc -> SetTexture(TexturesManager.GetNewTexture(L"UneTexture.dds", pDispositif));
		//// Puis, il est ajouté à la scène 
		//ListeScene.push_back(pBloc);

		std::unique_ptr<CBlocEffet1> pBloc = std::make_unique<CBlocEffet1>(2, 2, 2, pDispositif);

		// Lui assigner une texture 
		pBloc->SetTexture(TexturesManager.GetNewTexture(L"UneTexture.dds", pDispositif));

		// Puis, il est ajouté à la scène
		ListeScene.push_back(std::move(pBloc));


		// Le terrain est créé dans notre programme et sur le dispositif
		auto pTerrain = std::make_unique<CTerrain>(pDispositif);
		pTerrain->SetTexture(TexturesManager.GetNewTexture(L"UneTexture.dds", pDispositif));

		// Puis, il est ajouté à la scène
		ListeScene.push_back(std::move(pTerrain));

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

		EndRenderSceneSpecific();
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
	}

	// Spécifiques - Doivent être implantés
	virtual bool RunSpecific() = 0;
	virtual int InitialisationsSpecific() = 0;
	virtual double GetTimeIntervalsInSec(int64_t start, int64_t stop) const = 0;
	virtual TClasseDispositif* CreationDispositifSpecific(const CDS_MODE cdsMode) = 0;

	// Le dispositif de rendu 
	TClasseDispositif* pDispositif = nullptr;

	virtual void BeginRenderSceneSpecific() = 0;
	virtual void EndRenderSceneSpecific() = 0;
	
	// La seule scène 
	std::vector<std::unique_ptr<CObjet3D>> ListeScene;

	// Les matrices 
	//XMMATRIX m_MatView;
	//XMMATRIX m_MatProj;
	//XMMATRIX m_MatViewProj;

	bool AnimeScene(float tempsEcoule) {
		// Prendre en note le statut du clavier 
		GestionnaireDeSaisie.StatutClavier();

		// Prendre en note l’état de la souris 
		GestionnaireDeSaisie.SaisirEtatSouris();
		
		for (auto& object3D : ListeScene)
		{
			object3D->Anime(tempsEcoule);
		}
		return true;
	}

	// Le gestionnaire de texture 
	CGestionnaireDeTextures TexturesManager;

	CCamera freeCamera;
	CCamera levelCamera;
	ECameraType currentTypeCamera = FREE;
	CDIManipulateur GestionnaireDeSaisie;
};

} // namespace PM3D
