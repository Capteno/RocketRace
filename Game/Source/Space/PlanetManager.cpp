#include "stdafx.h"
#include "Space/PlanetManager.h"

#include "Audio/AudioManager.h"
#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "Light/LightId.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Resources/CreationWithBlender.h"
#include "Resources/OBJLoader.h"
#include "Utils/Constants.h"
#include "Utils/util.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// ================================================================== INITIALISATION ================================================================== //
	// ==================================================================================================================================================== //

	void PlanetManager::InitAllObjects() {
		InitSphere();
		InitMountains();
		InitTriggerEquator();

		biomeCold.Init();
		biomeWarm.Init();
	}

	void PlanetManager::InitSphere() {
		// Création de l'objet physx
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateSphereRigidStatic(INIT_TRANSFORM_PLANET, RADIUS_PLANET, ObjectType::Planet);

		if (physicsBody.Actor()) {
			PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor());

			// ========= A METTRE DANS UNE METHODE ========= //
			const PxU32 shapeCount = physicsBody.Actor()->getNbShapes();
			std::vector<PxShape*> shapes(shapeCount);
			physicsBody.Actor()->getShapes(shapes.data(), shapeCount);
			for (auto& shape : shapes) {
				shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
				shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, false);
			}
			// ============================================= //

			// Création du mesh
			OBJLoader loaderPlanet;
			loaderPlanet.Load(LoadParams{ "PlaneteEau.obj", DataPath("Models/Global/") });

			std::unique_ptr<MeshObject> planetDX = std::make_unique<MeshObject>(loaderPlanet);
			planetDX->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));

			sphere = std::make_unique<GameObject>(std::move(planetDX), std::move(physicsBody));
		}
	}

	void PlanetManager::InitMountains() {

		OBJLoader loaderMountain111;
		OBJLoader loaderMountain112;
		OBJLoader loaderMountain121;
		OBJLoader loaderMountain122;
		OBJLoader loaderMountain211;
		OBJLoader loaderMountain212;
		OBJLoader loaderMountain221;
		OBJLoader loaderMountain222;

		loaderMountain111.Load(LoadParams{ "ChaineMontagnes1-1-1.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain112.Load(LoadParams{ "ChaineMontagnes1-1-2.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain121.Load(LoadParams{ "ChaineMontagnes1-2-1.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain122.Load(LoadParams{ "ChaineMontagnes1-2-2.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain211.Load(LoadParams{ "ChaineMontagnes2-1-1.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain212.Load(LoadParams{ "ChaineMontagnes2-1-2.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain221.Load(LoadParams{ "ChaineMontagnes2-2-1.obj", DataPath("Models/Global/ChaineMontagnes/") });
		loaderMountain222.Load(LoadParams{ "ChaineMontagnes2-2-2.obj", DataPath("Models/Global/ChaineMontagnes/") });

		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(loaderMountain111, "ChaineMontagnes1-1-1.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(loaderMountain112, "ChaineMontagnes1-1-2.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));

		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(loaderMountain121, "ChaineMontagnes1-2-1.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(loaderMountain122, "ChaineMontagnes1-2-2.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));

		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(loaderMountain211, "ChaineMontagnes2-1-1.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(loaderMountain212, "ChaineMontagnes2-1-2.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));

		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(loaderMountain221, "ChaineMontagnes2-2-1.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(loaderMountain222, "ChaineMontagnes2-2-2.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
	}

	void PlanetManager::InitTriggerEquator() {
		OBJLoader loaderTriggerEquator;
		loaderTriggerEquator.Load(LoadParams{ "PlanTriggerEquateur.obj", DataPath("Models/Global/") });

		equator = CreationWithBlender::CreateGlobalCollidersCooked(loaderTriggerEquator, "PlanTriggerEquateur.obj", DataPath("Models/Global/"), ObjectType::DeadZone, true);
	}
	// ==================================================================================================================================================== //
	// ====================================================================== RUNNING ===================================================================== //
	// ==================================================================================================================================================== //

	void PlanetManager::SimulateGravity() {
		currentBiome->SimulateGravity();
	}

	void PlanetManager::Update() {
		if (isChangingBiome) {
			UpdateCurrentBiome();								// On inverse les pointeurs du biome courant / autre

			UpdatePhysXActors();								// Mis à jour de tous les actors PhysX

			UpdateSoundsNewBiome();								// Mis à jour des sons/OST du nouveau biome

			SetChangingBiome(false);
		}
		else {
			currentBiome->UpdateStaticActorsFromPhysXScene();	// On enlève tous les acteurs du biome actuel & On ajoute tous les acteurs statics dans le périmètre défini du véhicule au biome courant
		}
		currentBiome->Update();
	}

	void PlanetManager::UpdateCurrentBiome() noexcept {
		Biome* temp = currentBiome;
		currentBiome = otherBiome;
		otherBiome = temp;
	}

	void PlanetManager::UpdatePhysXActors() {
		otherBiome->RemoveAllActorsFromPhysXScene();			// On enlève tous les acteurs du biome que l'on vient de quitter
		currentBiome->AddDynamicsActorsToPhysXScene();			// On ajoute tous les acteurs dynamiques au biome courant
		currentBiome->AddStaticActorsToPhysXScene();			// On ajoute tous les acteurs statics dans le périmètre défini du véhicule au biome courant

		if (currentBiome->GetAnimals().size() > 0)
			currentBiome->ReplaceAnimals();					// On replace les animaus qu'on a envoyé dans l'espace intergalactique (pauvre vache)

		currentBiome->ReplaceBonusMalus();						// On ajoute le nombre de mysterie box que l'on a utilisé la dernière que l'on a été dans le biome	
	}

	void PlanetManager::UpdateSoundsNewBiome() {
		if (currentBiome == &biomeWarm) { AudioManager::GetInstance().OnEntryBiomeWarm(); }
		else { AudioManager::GetInstance().OnEntryBiomeCold(); }
	}

	void PlanetManager::Draw() {

		for (auto& mountain : mountains) {
			mountain->GetMesh()->Draw();
		}

		sphere->GetMesh()->Draw();
		currentBiome->Draw();
	}

	void PlanetManager::DrawShadowMap(LightId lightId) {

		for (auto& mountain : mountains) {
			mountain->GetMesh()->DrawShadowMap(lightId);
		}

		sphere->GetMesh()->DrawShadowMap(lightId);

		currentBiome->DrawShadowMap(lightId);
	}
} // namespace RocketRace
