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
#include "Terrain.h"


#include <iostream>
#include <fstream>
#include <vector>
#include <memory>

namespace PM3D
{
	constexpr int IMAGESPARSECONDE = 60;
	constexpr double EcartTemps = 1.0 / static_cast<double>(IMAGESPARSECONDE);
	constexpr float CAMERA_SPEED = 0.001f;
	constexpr float DIRECTION_Y_MAX = 1.0f;
	constexpr float DIRECTION_Y_MIN = -DIRECTION_Y_MAX;
	//enum ECameraType {
	//	FREE,
	//	LEVEL
	//};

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
protected:
	// Variables pour le temps de l’animation 
	int64_t TempsSuivant = 0;
	int64_t TempsCompteurPrecedent = 0;
	virtual int64_t GetTimeSpecific() const = 0;

	std::vector<std::unique_ptr<CObjet3D>> ListeScene; // La seule scène
	TClasseDispositif* pDispositif = nullptr; // Le dispositif de rendu 

	TClasseDispositif* GetDispositif() { return pDispositif; }

	CGestionnaireDeTextures TexturesManager; // Le gestionnaire de texture 

	CCamera freeCamera;
	CCamera levelCamera;
	ECameraType currentTypeCamera = FREE;
	CDIManipulateur GestionnaireDeSaisie; // Gestionnaire pour la saisie clavier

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
				// Gestion du changement de type de caméra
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

				// Gestion du déplacement et de la direction de la free cam
				if (currentTypeCamera == FREE) {
					const int64_t TempsCompteurCourant = GetTimeSpecific();
					const double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_UP)) // Déplacement de la caméra vers l'avant
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVector3Normalize(freeCamera.GetDirection()) * CAMERA_SPEED * TempsEcoule);
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LEFT)) // Déplacement de la caméra vers la gauche
					{
						XMVECTOR perpendicularVector = XMVector3Cross(freeCamera.GetDirection(), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVector3Normalize(perpendicularVector) * CAMERA_SPEED * TempsEcoule);
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_RIGHT)) // Déplacement de la caméra vers la droite
					{
						XMVECTOR perpendicularVector = XMVector3Cross(freeCamera.GetDirection(), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVector3Normalize(perpendicularVector) * -CAMERA_SPEED * TempsEcoule);
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_DOWN)) // Déplacement de la caméra vers l'arrière
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVector3Normalize(freeCamera.GetDirection()) * -CAMERA_SPEED * TempsEcoule);
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_A) || GestionnaireDeSaisie.ToucheAppuyee(DIK_Q)) // Rotation de la caméra vers la gauche
					{
						freeCamera.Rotate(TempsEcoule, -CAMERA_SPEED, 0.0f);
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_D)) // Rotation de la caméra vers la droite
					{
						freeCamera.Rotate(TempsEcoule, CAMERA_SPEED, 0.0f);
					}
					if ((GestionnaireDeSaisie.ToucheAppuyee(DIK_W) || GestionnaireDeSaisie.ToucheAppuyee(DIK_Z)) && XMVectorGetY(freeCamera.GetDirection()) < DIRECTION_Y_MAX) // Rotation de la caméra vers le haut
					{
						freeCamera.Rotate(TempsEcoule, 0.0f, -CAMERA_SPEED);
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_S) && XMVectorGetY(freeCamera.GetDirection()) > DIRECTION_Y_MIN) // Rotation de la caméra vers le bas
					{
						freeCamera.Rotate(TempsEcoule, 0.0f, CAMERA_SPEED);
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LSHIFT)) // Déplacement de la caméra vers le haut
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVectorSet(0.0f, CAMERA_SPEED * TempsEcoule, 0.0f, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LCONTROL)) // Déplacement de la caméra vers le bas
					{
						freeCamera.SetPosition(freeCamera.GetPosition() + XMVectorSet(0.0f, -CAMERA_SPEED * TempsEcoule, 0.0f, 0.0f));
					}
					freeCamera.Update();
				}
				else {
					const int64_t TempsCompteurCourant = GetTimeSpecific();
					const double TempsEcoule = GetTimeIntervalsInSec(TempsCompteurPrecedent, TempsCompteurCourant);

					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_RIGHT)) // Déplacement de la caméra vers la droite
					{
						levelCamera.SetPosition(levelCamera.GetPosition() + XMVectorSet(CAMERA_SPEED * TempsEcoule, 0.0f, 0.0f, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_LEFT)) // Déplacement de la caméra vers la gauche
					{
						levelCamera.SetPosition(levelCamera.GetPosition() + XMVectorSet(-CAMERA_SPEED * TempsEcoule, 0.0f, 0.0f, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_UP)) // Déplacement de la caméra vers la droite
					{
						levelCamera.SetPosition(levelCamera.GetPosition() + XMVectorSet(0.0f, 0.0f, CAMERA_SPEED * TempsEcoule, 0.0f));
					}
					if (GestionnaireDeSaisie.ToucheAppuyee(DIK_DOWN)) // Déplacement de la caméra vers le bas
					{
						levelCamera.SetPosition(levelCamera.GetPosition() + XMVectorSet(0.0f, 0.0f, -CAMERA_SPEED * TempsEcoule, 0.0f));
					}
					levelCamera.Update();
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
		freeCamera.Init(XMVectorSet(0.0f, 0.0f, -10.0f, 1.0f),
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
			TexturesManager.GetNewTexture(L"water.dds", pDispositif));
		ListeScene.push_back(std::move(pTerrain));

		// =============== Sphere ===============
		/*auto pSphere = std::make_unique<CSphere>(pDispositif);
		pSphere->SetTexture(TexturesManager.GetNewTexture(L"dirt.dds", pDispositif));
		ListeScene.push_back(std::move(pSphere));*/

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
	virtual void BeginRenderSceneSpecific() = 0;
	virtual void EndRenderSceneSpecific() = 0;
};

} // namespace PM3D
