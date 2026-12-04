#include "stdafx.h"
#include "Space/PlanetManager.h"

#include "Audio/AudioManager.h"
#include "GameObject/StaticMeshObject.h"
#include "GameObject/TypeObject.h"
#include "Light/TypeLight.h"
#include "MeshObject/ObjetMesh.h"
#include "PhysX/PhysXManager.h"
#include "Ressource/ChargeurOBJ.h"
#include "Ressource/CreationWithBlender.h"
#include "Utils/Constantes.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace PM3D
{
	// ==================================================================================================================================================== //
	// ================================================================== INITIALISATION ================================================================== //
	// ==================================================================================================================================================== //

	void PlanetManager::InitAllObjects() {
		InitSphere();
		InitMountains();
		InitTriggerEquateur();

		biomeCold.Init();
		biomeWarm.Init();
	}

	void PlanetManager::InitSphere() {
		// Création de l'objet physx
		PxRigidStatic* pPlanetPX = PhysXManager::GetInstance().CreateSphereRigidStatic(INIT_TRANSFORM_PLANET, RADIUS_PLANET, STypeObject::ePlanet);

		if (pPlanetPX != nullptr) {
			PhysXManager::GetInstance().GetScene()->addActor(*pPlanetPX);

			// ========= A METTRE DANS UNE METHODE ========= //
			const PxU32 shapeCount = pPlanetPX->getNbShapes();
			std::vector<PxShape*> shapes(shapeCount);
			pPlanetPX->getShapes(shapes.data(), shapeCount);
			for (auto& shape : shapes) {
				shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
				shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, false);
			}
			// ============================================= //

			// Création du mesh
			ChargeurOBJ chargeurPlanet;
			chargeurPlanet.Chargement(ParametresChargement{ "PlaneteEau.obj", ".\\Modeles\\Global\\" });

			std::unique_ptr<ObjetMesh> pPlanetDX = std::make_unique<ObjetMesh>(chargeurPlanet);
			pPlanetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));

			// Création du StaticMeshObject
			pSphere = std::make_unique<StaticMeshObject>(std::move(pPlanetDX), pPlanetPX);
		}
	}

	void PlanetManager::InitMountains() {

		ChargeurOBJ chargeurMontagne111;
		ChargeurOBJ chargeurMontagne112;
		ChargeurOBJ chargeurMontagne121;
		ChargeurOBJ chargeurMontagne122;
		ChargeurOBJ chargeurMontagne211;
		ChargeurOBJ chargeurMontagne212;
		ChargeurOBJ chargeurMontagne221;
		ChargeurOBJ chargeurMontagne222;

		chargeurMontagne111.Chargement(ParametresChargement{ "ChaineMontagnes1-1-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne112.Chargement(ParametresChargement{ "ChaineMontagnes1-1-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne121.Chargement(ParametresChargement{ "ChaineMontagnes1-2-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne122.Chargement(ParametresChargement{ "ChaineMontagnes1-2-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne211.Chargement(ParametresChargement{ "ChaineMontagnes2-1-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne212.Chargement(ParametresChargement{ "ChaineMontagnes2-1-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne221.Chargement(ParametresChargement{ "ChaineMontagnes2-2-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });
		chargeurMontagne222.Chargement(ParametresChargement{ "ChaineMontagnes2-2-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\" });

		pMountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(chargeurMontagne111, "ChaineMontagnes1-1-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\", STypeObject::eHardObject, true));
		pMountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(chargeurMontagne112, "ChaineMontagnes1-1-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\", STypeObject::eHardObject, true));

		pMountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(chargeurMontagne121, "ChaineMontagnes1-2-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\", STypeObject::eHardObject, true));
		pMountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(chargeurMontagne122, "ChaineMontagnes1-2-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\", STypeObject::eHardObject, true));

		pMountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(chargeurMontagne211, "ChaineMontagnes2-1-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\", STypeObject::eHardObject, true));
		pMountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(chargeurMontagne212, "ChaineMontagnes2-1-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\", STypeObject::eHardObject, true));

		pMountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(chargeurMontagne221, "ChaineMontagnes2-2-1.obj", ".\\Modeles\\Global\\ChaineMontagnes\\", STypeObject::eHardObject, true));
		pMountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(chargeurMontagne222, "ChaineMontagnes2-2-2.obj", ".\\Modeles\\Global\\ChaineMontagnes\\", STypeObject::eHardObject, true));
	}

	void PlanetManager::InitTriggerEquateur() {
		ChargeurOBJ chargeurTriggerEquateur;
		chargeurTriggerEquateur.Chargement(ParametresChargement{ "PlanTriggerEquateur.obj", ".\\Modeles\\Global\\" });

		pEquateur = CreationWithBlender::CreateGlobalCollidersCooked(chargeurTriggerEquateur, "PlanTriggerEquateur.obj", ".\\Modeles\\Global\\", STypeObject::eDeadZone, true);
	}
	// ==================================================================================================================================================== //
	// ====================================================================== RUNNING ===================================================================== //
	// ==================================================================================================================================================== //

	void PlanetManager::SimulateGravity() {
		pCurrentBiome->SimulateGravity();
	}

	void PlanetManager::Update() {
		if (isChangingBiome) {
			UpdateCurrentBiome();								// On inverse les pointeurs du biome courant / autre

			UpdatePhysXActors();								// Mis à jour de tous les actors PhysX

			UpdateSoundsNewBiome();								// Mis à jour des sons/OST du nouveau biome

			SetIsChangingBiome(false);
		}
		else {
			pCurrentBiome->UpdateStaticActorsFromPhysXScene();	// On enlève tous les acteurs du biome actuel & On ajoute tous les acteurs statics dans le périmètre défini du véhicule au biome courant
		}
		pCurrentBiome->Update();
	}

	void PlanetManager::UpdateCurrentBiome() noexcept {
		Biome* temp = pCurrentBiome;
		pCurrentBiome = pOtherBiome;
		pOtherBiome = temp;
	}

	void PlanetManager::UpdatePhysXActors() {
		pOtherBiome->RemoveAllActorsFromPhysXScene();			// On enlève tous les acteurs du biome que l'on vient de quitter
		pCurrentBiome->AddDynamicsActorsToPhysXScene();			// On ajoute tous les acteurs dynamiques au biome courant
		pCurrentBiome->AddStaticActorsToPhysXScene();			// On ajoute tous les acteurs statics dans le périmètre défini du véhicule au biome courant

		if (pCurrentBiome->GetAnimals().size() > 0)
			pCurrentBiome->ReplaceAnimals();					// On replace les animaus qu'on a envoyé dans l'espace intergalactique (pauvre vache)

		pCurrentBiome->ReplaceBonusMalus();						// On ajoute le nombre de mysterie box que l'on a utilisé la dernière que l'on a été dans le biome	
	}

	void PlanetManager::UpdateSoundsNewBiome() {
		if (pCurrentBiome == &biomeWarm) { AudioManager::GetInstance().OnEntryBiomeWarm(); }
		else { AudioManager::GetInstance().OnEntryBiomeCold(); }
	}

	void PlanetManager::Draw() {

		for (auto& moutain : pMountains) {
			moutain->GetMesh()->Draw();
		}

		pSphere->GetMesh()->Draw();
		pCurrentBiome->Draw();
	}

	void PlanetManager::DrawShadowMap(STypeLight::Enum typeLight) {

		for (auto& moutain : pMountains) {
			moutain->GetMesh()->DrawShadowMap(typeLight);
		}

		pSphere->GetMesh()->DrawShadowMap(typeLight);

		pCurrentBiome->DrawShadowMap(typeLight);
	}

	// ==================================================================================================================================================== //
	// ====================================================================== CLEANUP ===================================================================== //
	// ==================================================================================================================================================== //

	void PlanetManager::Cleanup() noexcept {
		// Ordre explicite : ces objets libèrent leurs acteurs PhysX, ils doivent disparaître avant PhysXManager::CleanupPhysics
		pMountains.clear();
		pSphere.reset();
		biomeWarm.Cleanup();
		biomeCold.Cleanup();
		pEquateur.reset();
	}
} // namespace PM3D
