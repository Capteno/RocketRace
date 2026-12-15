#include "stdafx.h"
#include "Space/PlanetManager.h"

#include "Audio/AudioManager.h"
#include "GameObject/GameObject.h"
#include "GameObject/ObjectType.h"
#include "Light/LightId.h"
#include "MeshObject/MeshObject.h"
#include "PhysX/PhysXManager.h"
#include "Render/MeshManager.h"
#include "Space/CreationWithBlender.h"
#include "Utils/Constants.h"
#include "Utils/Paths.h"

#include <PxPhysicsAPI.h>

#include <memory>
#include <vector>

using namespace DirectX;
using namespace physx;

namespace RocketRace
{
	// ==================================================================================================================================================== //
	// =================================================================== CYCLE DE VIE =================================================================== //
	// ==================================================================================================================================================== //

	void PlanetManager::InitAllObjects() {
		InitSphere();
		InitMountains();
		InitTriggerEquator();

		biomeCold.Init();
		biomeWarm.Init();
	}

	void PlanetManager::SimulateGravity() {
		currentBiome->SimulateGravity();
	}

	void PlanetManager::Update() {
		if (isChangingBiome) {
			UpdateCurrentBiome();

			UpdatePhysXActors();

			UpdateSoundsNewBiome();

			SetChangingBiome(false);
		}
		else {
			// Retire les acteurs du biome courant puis ajoute les acteurs statiques proches du véhicule
			currentBiome->UpdateStaticActorsFromPhysXScene();
		}
		currentBiome->Update();
	}

	// ==================================================================================================================================================== //
	// ====================================================================== RENDU ======================================================================= //
	// ==================================================================================================================================================== //

	void PlanetManager::Draw() {
		for (auto& mountain : mountains) {
			mountain->GetDrawable()->Draw();
		}

		sphere->GetDrawable()->Draw();
		currentBiome->Draw();
	}

	void PlanetManager::DrawShadowMap(LightId lightId) {
		for (auto& mountain : mountains) {
			mountain->GetDrawable()->DrawShadowMap(lightId);
		}

		sphere->GetDrawable()->DrawShadowMap(lightId);

		currentBiome->DrawShadowMap(lightId);
	}

	// ==================================================================================================================================================== //
	// ===================================================================== CRÉATION ===================================================================== //
	// ==================================================================================================================================================== //

	void PlanetManager::InitSphere() {
		PhysicsBody physicsBody = PhysXManager::GetInstance().CreateSphereRigidStatic(INIT_TRANSFORM_PLANET, RADIUS_PLANET, ObjectType::Planet);

		if (physicsBody.Actor()) {
			PhysXManager::GetInstance().GetScene()->addActor(*physicsBody.Actor());

			// Formes de collision simulées, pas des triggers
			const PxU32 shapeCount = physicsBody.Actor()->getNbShapes();
			std::vector<PxShape*> shapes(shapeCount);
			physicsBody.Actor()->getShapes(shapes.data(), shapeCount);
			for (auto& shape : shapes) {
				shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
				shape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, false);
			}

			std::unique_ptr<MeshObject> planetMesh = std::make_unique<MeshObject>(MeshManager::GetInstance().Get("PlaneteEau.obj", DataPath("Models/Global/")));
			planetMesh->UpdateMatScaling(XMMatrixScaling(RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f, RADIUS_PLANET + 0.3f));

			sphere = std::make_unique<GameObject>(std::move(planetMesh), std::move(physicsBody));
		}
	}

	void PlanetManager::InitMountains() {
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("ChaineMontagnes1-1-1.obj", DataPath("Models/Global/ChaineMontagnes/")), "ChaineMontagnes1-1-1.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("ChaineMontagnes1-1-2.obj", DataPath("Models/Global/ChaineMontagnes/")), "ChaineMontagnes1-1-2.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));

		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("ChaineMontagnes1-2-1.obj", DataPath("Models/Global/ChaineMontagnes/")), "ChaineMontagnes1-2-1.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("ChaineMontagnes1-2-2.obj", DataPath("Models/Global/ChaineMontagnes/")), "ChaineMontagnes1-2-2.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));

		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("ChaineMontagnes2-1-1.obj", DataPath("Models/Global/ChaineMontagnes/")), "ChaineMontagnes2-1-1.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("ChaineMontagnes2-1-2.obj", DataPath("Models/Global/ChaineMontagnes/")), "ChaineMontagnes2-1-2.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));

		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("ChaineMontagnes2-2-1.obj", DataPath("Models/Global/ChaineMontagnes/")), "ChaineMontagnes2-2-1.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
		mountains.push_back(CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("ChaineMontagnes2-2-2.obj", DataPath("Models/Global/ChaineMontagnes/")), "ChaineMontagnes2-2-2.obj", DataPath("Models/Global/ChaineMontagnes/"), ObjectType::HardObject, true));
	}

	void PlanetManager::InitTriggerEquator() {
		equator = CreationWithBlender::CreateGlobalCollidersCooked(MeshManager::GetInstance().Get("PlanTriggerEquateur.obj", DataPath("Models/Global/")), "PlanTriggerEquateur.obj", DataPath("Models/Global/"), ObjectType::DeadZone, true);
	}

	// ==================================================================================================================================================== //
	// =============================================================== CHANGEMENT DE BIOME ================================================================ //
	// ==================================================================================================================================================== //

	// Échange les pointeurs du biome courant et de l'autre biome
	void PlanetManager::UpdateCurrentBiome() noexcept {
		Biome* temp = currentBiome;
		currentBiome = otherBiome;
		otherBiome = temp;
	}

	void PlanetManager::UpdatePhysXActors() {
		otherBiome->RemoveAllActorsFromPhysXScene();
		currentBiome->AddDynamicsActorsToPhysXScene();
		currentBiome->AddStaticActorsToPhysXScene();	// seulement ceux proches du véhicule

		// Remet en place les animaux projetés dans l'espace
		if (currentBiome->GetAnimals().size() > 0) {
			currentBiome->ReplaceAnimals();
		}

		// Remet les boîtes mystère utilisées lors du dernier passage dans ce biome
		currentBiome->ReplaceBonusMalus();
	}

	void PlanetManager::UpdateSoundsNewBiome() {
		if (currentBiome == &biomeWarm) {
			AudioManager::GetInstance().OnEntryBiomeWarm();
		}
		else {
			AudioManager::GetInstance().OnEntryBiomeCold();
		}
	}
} // namespace RocketRace
