#pragma once
#include "Singleton.h"
#include "Dispositif.h"

#include "Bloc.h"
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

				// ===================================================== TEST DEPLACEMENT VEHICULE =================================== //
				Vehicle* pVehicle = PhysXManager::GetInstance().GetVehicleObject();
				UpdateInputs();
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
					if (inputManager.ToucheRelachee(DIK_ESCAPE)) {
						is_paused = !is_paused;
						if (is_paused) Chronometer::GetInstance().Pause();
						else Chronometer::GetInstance().Resume();
					}
					if (inputManager.is_leftbutton_released()) {
						auto etatSouris = inputManager.EtatSouris();
						UIManager::GetInstance().DetectClickOnButton(etatSouris.lX, etatSouris.lY, etatSouris.lZ);
						is_paused = !is_paused;
						if (is_paused) Chronometer::GetInstance().Pause();
						else Chronometer::GetInstance().Resume();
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
		 
		if (TempsEcoule > ECART_TEMPS) {	// Est-il temps de rendre l’image ?
			pDispositif->Present();	// Affichage optimisé 
			if (!is_paused) {
				PhysXManager::GetInstance().StepPhysics(true); // On simule la physique
				AnimeScene(TempsEcoule); // On prépare la prochaine image 
			}
			RenderScene(); // On rend l’image sur la surface de travail (tampon d’arrière plan) 
			TempsCompteurPrecedent = TempsCompteurCourant; // Calcul du temps du prochain affichage


			UIManager::GetInstance().UpdateUIObject("speed", std::to_wstring((int)abs(PhysXManager::GetInstance().GetVehicleObject()->GetCurrentSpeed())) + L" km/h");
			UIManager::GetInstance().UpdateUIObject("chrono", L"Elapsed Time : "+std::to_wstring((int)Chronometer::GetInstance().Elapsed()) + L" sec");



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
		DirectXMeshObject* pObjectSkybox = new DirectXMeshObject(std::move(pSkybox));


		// =========================================================== Centre de gravité ========================================================================= //
		// Création du mesh
		std::unique_ptr<Objet3D> pMeshCentreGravite = std::make_unique<Bloc>(SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, SIZE_GRAVITY_CENTER, pDispositif);
	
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
		// Constantes pour le mur
		const PxTransform transformMur(PxVec3(0.0f, -515.0f, 50.0f));
		const float xMur = 15.0f;
		const float yMur = 25.0f;
		const float zMur = 3.0f;

		// Création du mesh
		std::unique_ptr<Objet3D> pMeshMur = std::make_unique<Bloc>(xMur, yMur, zMur, pDispositif);
		pMeshMur->SetTexture(texturesManager.GetNewTexture(L"Textures/Lignearrivee.dds", pDispositif));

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
		// Création de l'objet physx
		PxRigidStatic* pPlanetPX = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(INIT_TRANSFORM_PLANET);
		PxShape* pShapePlanet = PhysXManager::GetInstance().GetPhysics()->createShape(PxSphereGeometry(RADIUS_PLANET), * PhysXManager::GetInstance().GetMaterial());
		if (pShapePlanet) {
			PxFilterData planetFilterData;
			planetFilterData.word0 = STypeObject::ePlanet;
			pShapePlanet->setSimulationFilterData(planetFilterData);
			pPlanetPX->attachShape(*pShapePlanet);
			pShapePlanet->release();
		}
		PhysXManager::GetInstance().GetScene()->addActor(*pPlanetPX);

		// Création du mesh
		ChargeurOBJ chargeurPlanet;
		chargeurPlanet.Chargement(ParametresChargement{ "planet.obj", ".\\modeles\\" });

		std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet, pDispositif);
		pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		StaticMeshObject* pObjectPlanet = new StaticMeshObject(std::move(pPlanetDX), pPlanetPX);


		// ================================================================ VEHICULE ============================================================================== //
		// Création du mesh
		ChargeurOBJ chargeurCar;
		chargeurCar.Chargement(ParametresChargement{ "car.obj", ".\\modeles\\" });

		std::unique_ptr<ObjetMesh> pCar = std::make_unique<ObjetMesh>(chargeurCar, pDispositif);
		pCar->UpdateMatScaling(XMMatrixScaling(2.0f, 2.0f, 2.0f));
		pCar->UpdateMatTranslation(XMMatrixTranslation(INIT_TRANSFORM_VEHICLE.p.x, INIT_TRANSFORM_VEHICLE.p.y, INIT_TRANSFORM_VEHICLE.p.z));

		// Création du Vehicle
		Vehicle* pVehicle = new Vehicle(std::move(pCar));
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
		auto pTexte2 = new AfficheurTexte(pDispositif, 300, 100,
			pPolice.get(), XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0));
		pTexte2->Ecrire(L"chrono");
		pAfficheurSprite->AjouterSpriteTexte(pTexte2->GetTextureView(), 0, 200);
		auto pTexte3 = new AfficheurTexte(pDispositif, 300, 100,
			pPolice.get(), XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0));
		pTexte3->Ecrire(L"speed");
		pAfficheurSprite->AjouterSpriteTexte(pTexte3->GetTextureView(), 0, 100);
		UIManager::GetInstance().AddUIObject("chrono", &UIElement(pTexte2, XMINT4(255, 255, 0, 0), XMINT4(0, 0, 0, 0)));
		UIManager::GetInstance().AddUIObject("speed", &UIElement(pTexte3, XMINT4(255, 255, 255, 255), XMINT4(0, 0, 0, 0)));
		new DirectXMeshObject(std::move(pAfficheurSprite));

		// ================================================================== Tunnel ================================================================================ //
		// Constantes pour le tunnel
		const PxTransform transformTunnel(PxVec3(0.0f, 0.0f, RADIUS_PLANET));
		const float xTunnel = 38.0f;
		const float yTunnel = 280.0f;
		const float zTunnel = 130.0f;

		// Load le .obj du tunnel
		ChargeurOBJ chargeurTunnel;
		chargeurTunnel.Chargement(ParametresChargement{ "tunnel.obj", ".\\modeles\\" , false, false});

		//Create the PhysX rigid static object with mesh geometry
		PxRigidStatic* pPhysXTunnel = PhysXManager::GetInstance().GetPhysics()->createRigidStatic(transformTunnel);
		PxMeshScale scaleObjPhysX(PxVec3(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f), PxQuat(PxIdentity));
		PxTriangleMesh* triangleMesh = cookMeshToShape(chargeurTunnel);
		PxTriangleMeshGeometry geom(triangleMesh, scaleObjPhysX);
		PxShape* pShapeTunnel = PhysXManager::GetInstance().GetPhysics()->createShape(geom, *PhysXManager::GetInstance().GetMaterial());
		
		if (pShapeTunnel) {
			PxFilterData tunnelFilterData;
			tunnelFilterData.word0 = STypeObject::eHardObject; 
			pShapeTunnel->setSimulationFilterData(tunnelFilterData);
			pPhysXTunnel->attachShape(*pShapeTunnel);
			pShapeTunnel->release();
		}

		// Add the PhysX actor to the scene
		PhysXManager::GetInstance().GetScene()->addActor(*pPhysXTunnel);

		std::unique_ptr<ObjetMesh> pTunnelDX = std::make_unique<ObjetMesh>(chargeurTunnel, pDispositif);
		pTunnelDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f, RADIUS_PLANET - 1.0f));

		// Création du StaticMeshObject
		StaticMeshObject* pObjectTunnel = new StaticMeshObject(std::move(pTunnelDX), pPhysXTunnel);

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



	PxTriangleMesh* Moteur::cookMeshToShape(ChargeurOBJ chargeur) {
		// Préparer les sommets et les indices
		std::vector<PxVec3> vertices;
		vertices.reserve(chargeur.GetNombreSommets());
		for (size_t i = 0; i < chargeur.GetNombreSommets(); ++i) {
			XMFLOAT3 pos = chargeur.GetPosition(i);
			vertices.emplace_back(PxVec3(pos.x, pos.y, pos.z));
		}

		const int* indices = static_cast<const int*>(chargeur.GetIndexData());
		size_t indexCount = chargeur.GetNombreIndex();

		// Décrire le mesh pour PhysX

		PxTriangleMeshDesc meshDesc;
		meshDesc.points.count = static_cast<uint32_t>(vertices.size());
		meshDesc.points.stride = sizeof(PxVec3);
		meshDesc.points.data = vertices.data();

		meshDesc.triangles.count = static_cast<uint32_t>(indexCount / 3);
		meshDesc.triangles.stride = 3 * sizeof(int);
		meshDesc.triangles.data = indices;

		PxTolerancesScale scaleCooking;
		PxCookingParams params(scaleCooking);

		PxDefaultMemoryOutputStream writeBuffer;
		//PxTriangleMeshCookingResult::Enum result = PxTriangleMeshCookingResult::eSUCCESS;
		bool status = PxCookTriangleMesh(params, meshDesc, writeBuffer);
		if (!status)
			return NULL;

		PxDefaultMemoryInputData readBuffer(writeBuffer.getData(), writeBuffer.getSize());
		PxTriangleMesh* triangleMesh = PhysXManager::GetInstance().GetPhysics()->createTriangleMesh(readBuffer);

		if (!triangleMesh)
		{
			std::cerr << "Erreur lors de la création du triangle mesh." << std::endl;
			return false;
		}

		return triangleMesh;
	}

};
} // namespace PM3D